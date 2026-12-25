#include "globals.h"
#include "gcode/gcode_parser.h"
#include "motion/planner.h"
#include "motion/stepper.h"
#include "peripheral/ocr.h"

#include <math.h>

#define MICROSECONDS_PER_SECOND 1000000.0
#define MIN_STEP_PULSE_MICROSECONDS 2U

static bool reject_direct_motion(const char* response)
{
    if (!GCODE_MotionBlockRejected(response)) {
        GCODE_ReportMotionFault();
        return false;
    }
    return true;
}

bool GCODE_ServiceDirectMotion(void)
{
    if (STEPPER_TakeFault()) {
        GCODE_ReportMotionFault();
        return false;
    }
    if (cnc_runtime.state == STATE_ALARM)
        return false;
    if (cnc_runtime.state != STATE_IDLE)
        return true;

    gcode_motion_block block;
    if (GCODE_CurrentMotionBlock(&block) != 0)
        return true;

    if (block.system_command != GCODE_SYSTEM_NONE ||
        block.nonmodal_command != 0U || block.tool_length_command != 0U ||
        bit_istrue(block.flags, GCODE_SPINDLE_ACTION | GCODE_COOLANT_ACTION |
                              GCODE_DWELL_ACTION | GCODE_PROGRAM_FLOW_ACTION |
                              GCODE_JOG_ACTION))
        return reject_direct_motion(GRBL_ERROR_UNSUPPORTED);

    if (block.axis_words == 0U) {
        if (!GCODE_MotionBlockAccepted()) {
            GCODE_ReportMotionFault();
            return false;
        }
        return true;
    }
    if (block.modal.motion != G0 && block.modal.motion != G1)
        return reject_direct_motion(GRBL_ERROR_UNSUPPORTED);

    const CNC_Settings* settings = SETTINGS_GetCurrent();
    if (settings->hard_limits_enable || settings->soft_limits_enable ||
        bit_istrue(settings->step_pulse_invert, block.axis_words) ||
        settings->step_pulse_time < MIN_STEP_PULSE_MICROSECONDS)
        return reject_direct_motion(GRBL_ERROR_UNSUPPORTED);

    float start[AXIS_COUNT], target[AXIS_COUNT];
    if (!GCODE_GetMachinePosition(start)) {
        GCODE_ReportMotionFault();
        return false;
    }
    motion_target_result_t target_result = GCODE_CalculateMotionTarget(&block, start, target);
    if (target_result == MOTION_TARGET_INVALID)
        return reject_direct_motion(GRBL_ERROR_INVALID_TARGET);
    if (target_result != MOTION_TARGET_OK) {
        GCODE_ReportMotionFault();
        return false;
    }

    int32_t axis_steps[AXIS_COUNT] = {0};
    uint32_t master_steps = 0U;
    unsigned int moving_axes = 0U;
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        if (bit_isfalse(block.axis_words, bit(axis)))
            continue;
        double target_steps = round((double)target[axis] * settings->steps_per_mm[axis]);
        if (!isfinite(target_steps) || target_steps < INT32_MIN || target_steps > INT32_MAX)
            return reject_direct_motion(GRBL_ERROR_INVALID_TARGET);
        int64_t difference = (int64_t)target_steps - cnc_runtime.position_steps[axis];
        if (difference < INT32_MIN || difference > INT32_MAX)
            return reject_direct_motion(GRBL_ERROR_INVALID_TARGET);
        axis_steps[axis] = (int32_t)difference;
        uint32_t count = (uint32_t)(difference < 0 ? -difference : difference);
        if (count != 0U)
            moving_axes++;
        if (count > master_steps)
            master_steps = count;
    }
    if (moving_axes > 2U)
        return reject_direct_motion(GRBL_ERROR_UNSUPPORTED);
    if (moving_axes == 0U) {
        if (!GCODE_MotionBlockAccepted()) {
            GCODE_ReportMotionFault();
            return false;
        }
        return true;
    }

    double path_length = 0.0;
    double max_rate = INFINITY;
    double acceleration = INFINITY;
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        double count = fabs((double)axis_steps[axis]);
        if (count == 0.0)
            continue;
        double steps_per_unit = settings->steps_per_mm[axis];
        double ratio = (double)master_steps / count;
        double axis_rate = settings->max_rate[axis] * steps_per_unit * ratio / 60.0;
        double axis_acceleration = settings->acceleration[axis] * steps_per_unit * ratio;
        if (!isfinite(axis_rate) || axis_rate <= 0.0 ||
            !isfinite(axis_acceleration) || axis_acceleration <= 0.0) {
            GCODE_ReportMotionFault();
            return false;
        }
        path_length = hypot(path_length, count / steps_per_unit);
        max_rate = min(max_rate, axis_rate);
        acceleration = min(acceleration, axis_acceleration);
    }
    if (!isfinite(path_length) || path_length <= 0.0) {
        GCODE_ReportMotionFault();
        return false;
    }

    double step_rate = max_rate;
    if (block.modal.motion == G1) {
        if (!isfinite(block.modal.feed_rate) || block.modal.feed_rate <= 0.0f)
            return reject_direct_motion(GRBL_ERROR_NO_FEED);
        double feed_rate = block.modal.feed_mode == G93 ?
            (double)block.modal.feed_rate * master_steps / 60.0 :
            (double)block.modal.feed_rate * master_steps / (60.0 * path_length);
        if (!isfinite(feed_rate) || feed_rate <= 0.0)
            return reject_direct_motion(GRBL_ERROR_UNSUPPORTED);
        step_rate = min(feed_rate, max_rate);
    }

    double pulse_ticks = ceil((double)settings->step_pulse_time *
                              OCR_TIMER_FREQUENCY / MICROSECONDS_PER_SECOND);
    if (pulse_ticks < 1.0 || pulse_ticks > UINT16_MAX)
        return reject_direct_motion(GRBL_ERROR_UNSUPPORTED);

    stepper_start_result_t result =
        STEPPER_StartDirect(axis_steps, step_rate, acceleration, (uint16_t)pulse_ticks,
                            settings->step_direction_invert,
                            settings->step_enable_invert != 0U,
                            settings->step_idle_delay);
    if (result == STEPPER_START_BUSY)
        return true;
    if (result == STEPPER_START_INVALID) {
        if (STEPPER_TakeFault()) {
            GCODE_ReportMotionFault();
            return false;
        }
        return reject_direct_motion(GRBL_ERROR_UNSUPPORTED);
    }
    if (result != STEPPER_START_OK && result != STEPPER_START_NO_MOTION) {
        GCODE_ReportMotionFault();
        return false;
    }
    if (!GCODE_MotionBlockAccepted()) {
        (void)STEPPER_Abort();
        GCODE_ReportMotionFault();
        return false;
    }
    return true;
}

bool GCODE_QueuePendingCommand(void)
{
    gcode_motion_block block;
    motion_plan_segment_t entry = {0};

    if (GCODE_CurrentMotionBlock(&block) != 0)
        return true;
    if (cnc_runtime.state == STATE_ALARM &&
        block.system_command != GCODE_SYSTEM_HOME)
        return false;

    entry.type = PLANNER_BLOCK_COMMAND;
    entry.line_number = block.line_number;
    entry.flags = block.flags & GCODE_LINE_NUMBER_PRESENT;
    entry.command = block;
    if (!planner_buffer_enqueue(&entry))
        return true;
    if (!GCODE_MotionBlockAccepted()) {
        GCODE_ReportPlannerFault();
        return false;
    }
    return true;
}


bool GCODE_ServicePendingMotion(double update_frequency)
{
    if (cnc_runtime.state == STATE_ALARM)
        return false;

    if (!isfinite(update_frequency) || update_frequency <= 0.0) {
        gcode_motion_block pending;
        if (GCODE_CurrentMotionBlock(&pending) == 0)
            GCODE_ReportPlannerFault();
        return false;
    }

    gcode_motion_block block;
    motion_plan_segment_t plan = {0};

    if (GCODE_CurrentMotionBlock(&block) != 0)
        return true;

    planner_result_t result =
        planner_create_plan(&block, &plan, update_frequency);
    bool handled;

    switch (result) {
        case PLANNER_RESULT_PLANNED:
        case PLANNER_RESULT_NO_MOTION:
            handled = GCODE_MotionBlockAccepted();
            break;

        case PLANNER_RESULT_INVALID_TARGET:
            handled = GCODE_MotionBlockRejected(GRBL_ERROR_INVALID_TARGET);
            break;

        case PLANNER_RESULT_ERROR:
            GCODE_ReportPlannerFault();
            return false;

        case PLANNER_RESULT_UNSUPPORTED_MOTION:
        case PLANNER_RESULT_UNSUPPORTED_FEED:
            handled = GCODE_MotionBlockRejected(GRBL_ERROR_UNSUPPORTED);
            break;

        case PLANNER_RESULT_INVALID_FEED:
            handled = GCODE_MotionBlockRejected(GRBL_ERROR_NO_FEED);
            break;

        case PLANNER_RESULT_FULL:
        case PLANNER_RESULT_PENDING:
            return true;

        default:
            GCODE_ReportPlannerFault();
            return false;
    }

    if (!handled)
        GCODE_ReportPlannerFault();
    return handled;
}