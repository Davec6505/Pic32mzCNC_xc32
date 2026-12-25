#include "globals.h"
#include "gcode/gcode_parser.h"
#include "motion/planner.h"

#include <math.h>

bool GCODE_RejectUnavailableMotion(void)
{
    if (cnc_runtime.state != STATE_IDLE && cnc_runtime.state != STATE_ALARM)
        return true;

    gcode_motion_block block;
    if (GCODE_CurrentMotionBlock(&block) != 0)
        return true;

    bool modal_only = block.axis_words == 0U &&
        block.system_command == GCODE_SYSTEM_NONE &&
        block.nonmodal_command == 0U && block.tool_length_command == 0U &&
        bit_isfalse(block.flags, GCODE_SPINDLE_ACTION | GCODE_COOLANT_ACTION |
                                GCODE_DWELL_ACTION | GCODE_PROGRAM_FLOW_ACTION |
                                GCODE_JOG_ACTION);
    bool handled = modal_only ? GCODE_MotionBlockAccepted() :
        GCODE_MotionBlockRejected(GRBL_ERROR_UNSUPPORTED);
    if (!handled)
        GCODE_ReportPlannerFault();
    return handled;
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
