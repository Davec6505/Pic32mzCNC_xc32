#include "planner.h"

#include <math.h>


#define PLANNER_MAX_BLOCK_ENTRIES 4U



static planner_buffer_t planner_buffer;
static bool planner_buffer_enqueue_entries(const motion_plan_segment_t* entries,
                                           uint32_t count);

bool planner_buffer_init(const float machine_position[AXIS_COUNT])
{
    if(machine_position == NULL)
        return false; 
    
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++){
        if(!isfinite(machine_position[axis]))
          return false;
    }

    memcpy(planner_buffer.planned_position, machine_position, sizeof(planner_buffer.planned_position));

    planner_buffer.read_index = 0U;
    planner_buffer.write_index = 0U;
    planner_buffer.flags = 0U;

    return true;
}





planner_result_t planner_create_plan(const gcode_motion_block* block, motion_plan_segment_t *plan, double update_frequency){
    if (block == NULL || plan == NULL || !isfinite(update_frequency) || update_frequency <= 0.0)
        return PLANNER_RESULT_ERROR;

    bool has_accessory = bit_istrue(block->flags, GCODE_SPINDLE_ACTION | GCODE_COOLANT_ACTION);
    bool has_dwell = bit_istrue(block->flags, GCODE_DWELL_ACTION);
    bool has_program_flow = bit_istrue(block->flags, GCODE_PROGRAM_FLOW_ACTION);
    bool has_actions = has_accessory || has_dwell || has_program_flow;
    if (has_dwell && (!isfinite(block->dwell_seconds) || block->dwell_seconds < 0.0f))
        return PLANNER_RESULT_ERROR;
    if (has_accessory && (!isfinite(block->modal.spindle_speed) || block->modal.spindle_speed < 0.0f))
        return PLANNER_RESULT_ERROR;
    if (block->modal.motion != G0 && block->modal.motion != G1 &&
        block->modal.motion != G2 && block->modal.motion != G3 && block->modal.motion != G80)
        return PLANNER_RESULT_UNSUPPORTED_MOTION;
    if (block->modal.motion == G80 && block->axis_words != 0U)
        return PLANNER_RESULT_UNSUPPORTED_MOTION;

    bool is_arc = block->modal.motion == G2 || block->modal.motion == G3;
    if (is_arc || bit_istrue(planner_buffer.flags, PLANNER_DEFER_KINEMATICS)) {
        motion_plan_segment_t command = {0};
        command.type = is_arc ? PLANNER_BLOCK_ARC : PLANNER_BLOCK_COMMAND;
        command.flags = block->flags & GCODE_LINE_NUMBER_PRESENT;
        command.line_number = block->line_number;
        command.command = *block;
        if (!planner_buffer_enqueue_entries(&command, 1U))
            return PLANNER_RESULT_FULL;
        bit_true(planner_buffer.flags, PLANNER_DEFER_KINEMATICS);
        *plan = command;
        return PLANNER_RESULT_PLANNED;
    }

    bool calculate_motion = block->modal.motion != G80 &&
        !(has_actions && block->axis_words == 0U);
    float target_position[AXIS_COUNT];
    motion_plan_segment_t candidate = {0};
    bool has_motion = false;

    if (calculate_motion) {
        motion_target_result_t target_result =
            GCODE_CalculateMotionTarget(block, planner_buffer.planned_position, target_position);
        if (target_result == MOTION_TARGET_INVALID)
            return PLANNER_RESULT_INVALID_TARGET;
        if (target_result != MOTION_TARGET_OK)
            return PLANNER_RESULT_ERROR;

        const CNC_Settings* settings = SETTINGS_GetCurrent();
        planner_geometry_result_t geometry_result = planner_calculate_geometry(
            planner_buffer.planned_position, target_position, settings->steps_per_mm,
            &candidate.cruise);
        if (geometry_result == PLANNER_GEOMETRY_INVALID_MOVE)
            return PLANNER_RESULT_INVALID_TARGET;
        if (geometry_result != PLANNER_GEOMETRY_OK)
            return PLANNER_RESULT_ERROR;

        if (block->modal.motion == G1 &&
            (!isfinite(block->modal.feed_rate) || block->modal.feed_rate <= 0.0f))
            return PLANNER_RESULT_INVALID_FEED;

        has_motion = candidate.cruise.total_steps != 0U;
        if (has_motion) {
            double max_step_rate;
            double max_step_acceleration;
            if (!planner_calculate_axis_limits(&candidate.cruise, settings,
                                               &max_step_rate, &max_step_acceleration))
                return PLANNER_RESULT_ERROR;

            double nominal_step_rate = max_step_rate;
            if (block->modal.motion == G1) {
                double feed_step_rate;
                if (block->modal.feed_mode == G93) {
                    feed_step_rate = (double)block->modal.feed_rate *
                                     candidate.cruise.total_steps / 60.0;
                    if (!isfinite(feed_step_rate) || feed_step_rate <= 0.0)
                        return PLANNER_RESULT_ERROR;
                } else {
                    double path_length;
                    if (!planner_calculate_path_length(&candidate.cruise, settings->steps_per_mm, &path_length) ||
                        !planner_calculate_feed_step_rate(block->modal.feed_rate, path_length,
                                                          candidate.cruise.total_steps, &feed_step_rate))
                        return PLANNER_RESULT_ERROR;
                }
                if (planner_feed_below_dds_resolution(feed_step_rate, update_frequency))
                    return PLANNER_RESULT_UNSUPPORTED_FEED;
                nominal_step_rate = planner_limit_step_rate(feed_step_rate, max_step_rate);
                if (nominal_step_rate <= 0.0)
                    return PLANNER_RESULT_ERROR;
            }

            nominal_step_rate = planner_limit_step_rate(nominal_step_rate,
                                                         update_frequency / DDS_MIN_TICKS_PER_STEP);
            if (!planner_step_rate_to_dds(nominal_step_rate, update_frequency,
                                          &candidate.cruise.nominal_step_rate_dds))
                return PLANNER_RESULT_ERROR;
            if (!isfinite(max_step_acceleration) || max_step_acceleration < 1.0 ||
                max_step_acceleration > (double)UINT32_MAX)
                return PLANNER_RESULT_ERROR;
            candidate.cruise.max_acceleration_steps_per_s2 = (uint32_t)max_step_acceleration;
            candidate.cruise.cruise_steps = candidate.cruise.total_steps;
        }
    }

    motion_plan_segment_t entries[PLANNER_MAX_BLOCK_ENTRIES] = {0};
    uint32_t count = 0U;
    if (has_accessory) {
        entries[count].type = PLANNER_BLOCK_ACCESSORY;
        entries[count].flags = block->flags & (GCODE_SPINDLE_ACTION | GCODE_COOLANT_ACTION);
        entries[count].spindle = block->modal.spindle;
        entries[count].coolant = block->modal.coolant;
        entries[count].spindle_speed = block->modal.spindle_speed;
        count++;
    }
    if (has_dwell) {
        entries[count].type = PLANNER_BLOCK_DWELL;
        entries[count].dwell_seconds = block->dwell_seconds;
        count++;
    }
    uint32_t motion_index = count;
    if (has_motion)
        entries[count++] = candidate;
    if (has_program_flow) {
        entries[count].type = PLANNER_BLOCK_PROGRAM_FLOW;
        entries[count].program_flow = block->program_flow;
        count++;
    }
    for (uint32_t i = 0U; i < count; i++) {
        entries[i].line_number = block->line_number;
        if (bit_istrue(block->flags, GCODE_LINE_NUMBER_PRESENT))
            bit_true(entries[i].flags, GCODE_LINE_NUMBER_PRESENT);
    }
    if (count != 0U && !planner_buffer_enqueue_entries(entries, count))
        return PLANNER_RESULT_FULL;

    if (count != 0U)
        *plan = entries[has_motion ? motion_index : 0U];
    if (calculate_motion)
        memcpy(planner_buffer.planned_position, target_position, sizeof(planner_buffer.planned_position));
    return count != 0U ? PLANNER_RESULT_PLANNED : PLANNER_RESULT_NO_MOTION;
}



bool planner_calculate_axis_limits(const motion_plan_t* geometry,
                                   const CNC_Settings* settings,
                                   double* max_step_rate,
                                   double* max_step_acceleration)
{
    if (geometry == NULL || settings == NULL ||
        max_step_rate == NULL || max_step_acceleration == NULL ||
        geometry->total_steps == 0U)
        return false;

    double rate_limit = INFINITY;
    double acceleration_limit = INFINITY;
    double largest_axis_steps = 0.0;
    double master_steps = (double)geometry->total_steps;

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        double axis_steps = fabs((double)geometry->axis_steps[axis]);

        if (axis_steps == 0.0)
            continue;

        if (axis_steps > largest_axis_steps)
            largest_axis_steps = axis_steps;

        double steps_per_mm = settings->steps_per_mm[axis];
        double max_rate = settings->max_rate[axis];
        double acceleration = settings->acceleration[axis];

        if (!isfinite(steps_per_mm) || steps_per_mm <= 0.0 ||
            !isfinite(max_rate) || max_rate <= 0.0 ||
            !isfinite(acceleration) || acceleration <= 0.0)
            return false;

        double ratio = master_steps / axis_steps;
        double axis_rate_limit = max_rate * steps_per_mm / 60.0 * ratio;
        double axis_acceleration_limit = acceleration * steps_per_mm * ratio;

        if (axis_rate_limit < rate_limit)
            rate_limit = axis_rate_limit;
        if (axis_acceleration_limit < acceleration_limit)
            acceleration_limit = axis_acceleration_limit;
    }

    if (largest_axis_steps != master_steps)
        return false;

    *max_step_rate = rate_limit;
    *max_step_acceleration = acceleration_limit;
    return true;
}


double planner_limit_step_rate(double requested_step_rate,double axis_limit)
{
    if (!isfinite(requested_step_rate) || requested_step_rate <= 0.0 ||
        !isfinite(axis_limit) || axis_limit <= 0.0)
        return 0.0;

    return min(requested_step_rate, axis_limit);
}

static bool planner_buffer_enqueue_entries(const motion_plan_segment_t* entries,
                                           uint32_t count)
{
    if (entries == NULL || count == 0U || count > PLANNER_BUFFER_SIZE)
        return false;
    uint32_t used = planner_buffer.write_index - planner_buffer.read_index;
    if (used > PLANNER_BUFFER_SIZE || count > PLANNER_BUFFER_SIZE - used)
        return false;

    for (uint32_t i = 0U; i < count; i++) {
        uint32_t slot = (planner_buffer.write_index + i) & (PLANNER_BUFFER_SIZE - 1U);
        planner_buffer.blocks[slot] = entries[i];
    }
    planner_buffer.write_index += count;
    return true;
}

bool planner_buffer_enqueue(const motion_plan_segment_t *plan){
    return planner_buffer_enqueue_entries(plan, 1U);
}

bool planner_buffer_peek(uint32_t offset, motion_plan_segment_t **plan){
    if (plan == NULL || offset >= planner_buffer_count()) {
        return false; // Offset out of range
    }

    uint32_t slot =
        (planner_buffer.read_index + offset) & (PLANNER_BUFFER_SIZE - 1U);
    *plan = &planner_buffer.blocks[slot];

    return true;
}



bool planner_buffer_dequeue(motion_plan_segment_t *destination){
    if (destination == NULL ||
        planner_buffer.read_index == planner_buffer.write_index) {
        return false; // Buffer is empty
    }

    uint32_t slot = planner_buffer.read_index & (PLANNER_BUFFER_SIZE - 1U);
    *destination = planner_buffer.blocks[slot];
    planner_buffer.read_index++;

    return true;
}

uint8_t planner_buffer_count(void){
    uint32_t used = planner_buffer.write_index - planner_buffer.read_index;
    return (uint8_t)used;
}

