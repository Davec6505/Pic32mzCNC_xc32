#include "planner.h"

#include <float.h>
#include <math.h>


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
    planner_buffer.claim_index = 0U;
    planner_buffer.write_index = 0U;
    planner_buffer.exit_speed = 0.0;
    planner_buffer.flags = 0U;

    return true;
}

static bool planner_recalculate(motion_plan_segment_t* added)
{
    uint32_t total = planner_buffer.write_index - planner_buffer.read_index;
    uint32_t used = planner_buffer.write_index - planner_buffer.claim_index;
    if (added == NULL || total >= PLANNER_BUFFER_SIZE || used > total)
        return false;

    double maximum[PLANNER_BUFFER_SIZE] = {0};
    double entry[PLANNER_BUFFER_SIZE] = {0};
    double exit_speed[PLANNER_BUFFER_SIZE] = {0};
    motion_plan_segment_t* previous = NULL;

    for (uint32_t i = 0U; i <= used; i++) {
        motion_plan_segment_t* current = i == used ? added :
            &planner_buffer.blocks[(planner_buffer.claim_index + i) &
                                    (PLANNER_BUFFER_SIZE - 1U)];
        motion_plan_t* motion = &current->cruise;
        if ((unsigned int)current->type > (unsigned int)PLANNER_BLOCK_PROGRAM_FLOW)
            return false;
        if (current->type != PLANNER_BLOCK_MOTION) {
            previous = NULL;
            continue;
        }
        if (motion->total_steps == 0U ||
            !isfinite(motion->nominal_step_rate) || motion->nominal_step_rate <= 0.0 ||
            motion->max_acceleration_steps_per_s2 == 0U ||
            !isfinite(motion->path_length) || motion->path_length <= 0.0 ||
            !isfinite(motion->nominal_speed) || motion->nominal_speed <= 0.0 ||
            !isfinite(motion->acceleration) || motion->acceleration <= 0.0 ||
            !isfinite(motion->junction_deviation) || motion->junction_deviation < 0.0f)
            return false;
        double magnitude = 0.0;
        uint32_t largest_axis_steps = 0U;
        for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++) {
            int32_t axis_steps = motion->axis_steps[axis];
            uint32_t steps = axis_steps < 0 ?
                (uint32_t)(-(int64_t)axis_steps) : (uint32_t)axis_steps;
            if (steps > largest_axis_steps)
                largest_axis_steps = steps;
            if (!isfinite(motion->unit_vector[axis]) ||
                (axis_steps == 0 && motion->unit_vector[axis] != 0.0) ||
                (axis_steps > 0 && motion->unit_vector[axis] <= 0.0) ||
                (axis_steps < 0 && motion->unit_vector[axis] >= 0.0))
                return false;
            if (motion->unit_vector[axis] != 0.0 &&
                (!isfinite(motion->axis_acceleration[axis]) ||
                 motion->axis_acceleration[axis] <= 0.0f))
                return false;
            magnitude = hypot(magnitude, motion->unit_vector[axis]);
        }
        if (largest_axis_steps != motion->total_steps ||
            !isfinite(magnitude) || fabs(magnitude - 1.0) > 0.000001)
            return false;

        if (i == 0U && planner_buffer.exit_speed > motion->nominal_speed)
            return false;
        if (i == 0U)
            maximum[i] = planner_buffer.exit_speed;
        if (previous != NULL &&
            bit_isfalse(current->flags, GCODE_SPINDLE_ACTION |
                                       GCODE_COOLANT_ACTION |
                                       GCODE_DWELL_ACTION) &&
            bit_isfalse(previous->flags, GCODE_PROGRAM_FLOW_ACTION)) {
            motion_plan_t* prior = &previous->cruise;
            double dot = 0.0;
            double difference = 0.0;
            for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++) {
                dot += prior->unit_vector[axis] * motion->unit_vector[axis];
                difference = hypot(difference, motion->unit_vector[axis] -
                                               prior->unit_vector[axis]);
            }
            dot = fmax(-1.0, fmin(1.0, dot));
            double limit = fmin(prior->nominal_speed, motion->nominal_speed);
            if (dot >= 0.999999) {
                maximum[i] = limit;
            } else if (dot > -0.999999 && difference > 0.0) {
                double junction_acceleration = INFINITY;
                for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++) {
                    double component = fabs(motion->unit_vector[axis] -
                                            prior->unit_vector[axis]) / difference;
                    if (component > 0.0) {
                        double axis_limit = INFINITY;
                        if (isfinite(prior->axis_acceleration[axis]) &&
                            prior->axis_acceleration[axis] > 0.0f)
                            axis_limit = prior->axis_acceleration[axis];
                        if (isfinite(motion->axis_acceleration[axis]) &&
                            motion->axis_acceleration[axis] > 0.0f)
                            axis_limit = fmin(axis_limit, motion->axis_acceleration[axis]);
                        junction_acceleration = fmin(junction_acceleration,
                                                     axis_limit / component);
                    }
                }
                double half_angle = sqrt((1.0 + dot) * 0.5);
                double deviation = fmin(prior->junction_deviation,
                                        motion->junction_deviation);
                double junction_speed = sqrt(junction_acceleration * deviation *
                                             half_angle / (1.0 - half_angle));
                if (!isfinite(junction_speed))
                    return false;
                maximum[i] = fmin(limit, junction_speed);
            }
        }
        previous = current;
    }

    double next_speed = 0.0;
    for (uint32_t i = used + 1U; i > 0U; i--) {
        uint32_t index = i - 1U;
        motion_plan_segment_t* current = index == used ? added :
            &planner_buffer.blocks[(planner_buffer.claim_index + index) &
                                   (PLANNER_BUFFER_SIZE - 1U)];
        if (current->type != PLANNER_BLOCK_MOTION) {
            next_speed = 0.0;
            continue;
        }
        double reachable = hypot(next_speed, sqrt(2.0 * current->cruise.acceleration *
                                                   current->cruise.path_length));
        if (!isfinite(reachable))
            return false;
        entry[index] = fmin(maximum[index], reachable);
        next_speed = entry[index];
    }

    if (planner_buffer.exit_speed > 0.0 &&
        (entry[0] != planner_buffer.exit_speed ||
         (used == 0U ? added : &planner_buffer.blocks[planner_buffer.claim_index &
                                                      (PLANNER_BUFFER_SIZE - 1U)])->type !=
             PLANNER_BLOCK_MOTION))
        return false;

    double reachable = planner_buffer.exit_speed;
    uint32_t previous_index = 0U;
    previous = NULL;
    for (uint32_t i = 0U; i <= used; i++) {
        motion_plan_segment_t* current = i == used ? added :
            &planner_buffer.blocks[(planner_buffer.claim_index + i) &
                                   (PLANNER_BUFFER_SIZE - 1U)];
        if (current->type != PLANNER_BLOCK_MOTION) {
            previous = NULL;
            reachable = 0.0;
            continue;
        }
        entry[i] = fmin(entry[i], reachable);
        if (previous != NULL)
            exit_speed[previous_index] = entry[i];
        reachable = hypot(entry[i], sqrt(2.0 * current->cruise.acceleration *
                                            current->cruise.path_length));
        if (!isfinite(reachable))
            return false;
        previous = current;
        previous_index = i;
    }

    /* Validate every conversion before publishing any recalculated profiles. */
    for (uint32_t i = 0U; i <= used; i++) {
        motion_plan_segment_t* current = i == used ? added :
            &planner_buffer.blocks[(planner_buffer.claim_index + i) &
                                    (PLANNER_BUFFER_SIZE - 1U)];
        if (current->type == PLANNER_BLOCK_MOTION) {
            double scale = (double)current->cruise.total_steps /
                            current->cruise.path_length;
            double entry_step_rate = entry[i] * scale;
            double exit_step_rate = exit_speed[i] * scale;
            double nominal_step_rate = current->cruise.nominal_speed * scale;
            double acceleration = current->cruise.acceleration * scale;
            if (!isfinite(scale) || scale <= 0.0 ||
                !isfinite(entry_step_rate) || !isfinite(exit_step_rate) ||
                !isfinite(nominal_step_rate) || nominal_step_rate <= 0.0 ||
                !isfinite(acceleration) || acceleration <= 0.0 ||
                fabs(nominal_step_rate - current->cruise.nominal_step_rate) >
                    16.0 * DBL_EPSILON *
                    fmax(nominal_step_rate, current->cruise.nominal_step_rate) ||
                fabs(acceleration - current->cruise.max_acceleration_steps_per_s2) >
                    16.0 * DBL_EPSILON *
                    fmax(acceleration, current->cruise.max_acceleration_steps_per_s2) ||
                (entry[i] > 0.0 && entry_step_rate == 0.0) ||
                (exit_speed[i] > 0.0 && exit_step_rate == 0.0))
                return false;
        }
    }

    for (uint32_t i = 0U; i <= used; i++) {
        motion_plan_segment_t* current = i == used ? added :
            &planner_buffer.blocks[(planner_buffer.claim_index + i) &
                                   (PLANNER_BUFFER_SIZE - 1U)];
        if (current->type == PLANNER_BLOCK_MOTION) {
            double scale = (double)current->cruise.total_steps /
                           current->cruise.path_length;
            current->cruise.max_entry_speed = maximum[i];
            current->cruise.entry_speed = entry[i];
            current->cruise.exit_speed = exit_speed[i];
            current->cruise.entry_step_rate = entry[i] * scale;
            current->cruise.exit_step_rate = exit_speed[i] * scale;
        }
    }
    return true;
}




planner_result_t planner_create_plan(const gcode_motion_block* block, motion_plan_segment_t *plan){
    if (block == NULL || plan == NULL)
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
            double path_length;
            if (!planner_calculate_axis_limits(&candidate.cruise, settings,
                                                &max_step_rate, &max_step_acceleration) ||
                !planner_calculate_path_length(&candidate.cruise, settings->steps_per_mm,
                                                &path_length) ||
                !isfinite(settings->junction_deviation) || settings->junction_deviation < 0.0f)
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
                    if (!planner_calculate_feed_step_rate(block->modal.feed_rate, path_length,
                                                            candidate.cruise.total_steps, &feed_step_rate))
                        return PLANNER_RESULT_ERROR;
                }
                nominal_step_rate = planner_limit_step_rate(feed_step_rate, max_step_rate);
                if (nominal_step_rate <= 0.0)
                    return PLANNER_RESULT_ERROR;
            }

            candidate.cruise.nominal_step_rate = nominal_step_rate;
            if (!isfinite(max_step_acceleration) || max_step_acceleration < 1.0 ||
                max_step_acceleration > (double)UINT32_MAX)
                return PLANNER_RESULT_ERROR;
            candidate.cruise.max_acceleration_steps_per_s2 = (uint32_t)max_step_acceleration;
            candidate.cruise.cruise_steps = candidate.cruise.total_steps;
            candidate.cruise.path_length = path_length;
            candidate.cruise.nominal_speed = nominal_step_rate * path_length /
                                             candidate.cruise.total_steps;
            candidate.cruise.acceleration =
                (double)candidate.cruise.max_acceleration_steps_per_s2 * path_length /
                candidate.cruise.total_steps;
            candidate.cruise.junction_deviation = settings->junction_deviation;
            if (!isfinite(candidate.cruise.nominal_speed) ||
                candidate.cruise.nominal_speed <= 0.0 ||
                !isfinite(candidate.cruise.acceleration) ||
                candidate.cruise.acceleration <= 0.0)
                return PLANNER_RESULT_ERROR;
            for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++) {
                if (candidate.cruise.axis_steps[axis] != 0 &&
                    (!isfinite(settings->acceleration[axis]) ||
                     settings->acceleration[axis] <= 0.0f))
                    return PLANNER_RESULT_ERROR;
                candidate.cruise.axis_acceleration[axis] = settings->acceleration[axis];
                candidate.cruise.unit_vector[axis] =
                    ((double)candidate.cruise.axis_steps[axis] /
                     settings->steps_per_mm[axis]) / path_length;
            }
        }
    }

    if (!has_motion && !has_actions) {
        if (calculate_motion)
            memcpy(planner_buffer.planned_position, target_position,
                   sizeof(planner_buffer.planned_position));
        return PLANNER_RESULT_NO_MOTION;
    }

    if (has_motion)
        candidate.type = PLANNER_BLOCK_MOTION;
    else if (has_accessory)
        candidate.type = PLANNER_BLOCK_ACCESSORY;
    else if (has_dwell)
        candidate.type = PLANNER_BLOCK_DWELL;
    else
        candidate.type = PLANNER_BLOCK_PROGRAM_FLOW;

    if (has_accessory) {
        if (bit_istrue(block->flags, GCODE_SPINDLE_ACTION))
            bit_true(candidate.flags, GCODE_SPINDLE_ACTION);
        if (bit_istrue(block->flags, GCODE_COOLANT_ACTION))
            bit_true(candidate.flags, GCODE_COOLANT_ACTION);
        candidate.spindle = block->modal.spindle;
        candidate.coolant = block->modal.coolant;
        candidate.spindle_speed = block->modal.spindle_speed;
    }
    if (has_dwell) {
        bit_true(candidate.flags, GCODE_DWELL_ACTION);
        candidate.dwell_seconds = block->dwell_seconds;
    }
    if (has_program_flow) {
        bit_true(candidate.flags, GCODE_PROGRAM_FLOW_ACTION);
        candidate.program_flow = block->program_flow;
    }
    candidate.line_number = block->line_number;
    if (bit_istrue(block->flags, GCODE_LINE_NUMBER_PRESENT))
        bit_true(candidate.flags, GCODE_LINE_NUMBER_PRESENT);
    if (bit_istrue(block->flags, GCODE_JOG_ACTION))
        bit_true(candidate.flags, GCODE_JOG_ACTION);
    if (planner_buffer.write_index - planner_buffer.read_index >= PLANNER_BUFFER_SIZE)
        return PLANNER_RESULT_FULL;
    if (!planner_recalculate(&candidate))
        return PLANNER_RESULT_ERROR;
    if (!planner_buffer_enqueue_entries(&candidate, 1U))
        return PLANNER_RESULT_FULL;

    *plan = candidate;
    if (calculate_motion)
        memcpy(planner_buffer.planned_position, target_position, sizeof(planner_buffer.planned_position));
    return PLANNER_RESULT_PLANNED;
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
    if (plan == NULL ||
        planner_buffer.write_index - planner_buffer.read_index >= PLANNER_BUFFER_SIZE)
        return false;

    motion_plan_segment_t candidate = *plan;
    if (!planner_recalculate(&candidate))
        return false;
    return planner_buffer_enqueue_entries(&candidate, 1U);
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
    uint32_t total = planner_buffer.write_index - planner_buffer.read_index;
    uint32_t claimed = planner_buffer.claim_index - planner_buffer.read_index;
    if (destination == NULL || total == 0U || total > PLANNER_BUFFER_SIZE ||
        claimed > total) {
        return false;
    }

    if (claimed == 0U) {
        if (planner_buffer.exit_speed != 0.0)
            return false;
        planner_buffer.claim_index++;
    }

    uint32_t slot = planner_buffer.read_index & (PLANNER_BUFFER_SIZE - 1U);
    *destination = planner_buffer.blocks[slot];
    planner_buffer.read_index++;

    return true;
}

bool planner_buffer_claim(motion_plan_segment_t *destination)
{
    uint32_t total = planner_buffer.write_index - planner_buffer.read_index;
    uint32_t used = planner_buffer.write_index - planner_buffer.claim_index;
    if (destination == NULL || used == 0U || used > total ||
        total > PLANNER_BUFFER_SIZE)
        return false;

    uint32_t slot = planner_buffer.claim_index & (PLANNER_BUFFER_SIZE - 1U);
    motion_plan_segment_t* current = &planner_buffer.blocks[slot];
    if ((unsigned int)current->type > (unsigned int)PLANNER_BLOCK_PROGRAM_FLOW)
        return false;
    double exit_speed = 0.0;
    if (current->type == PLANNER_BLOCK_MOTION) {
        if (!isfinite(current->cruise.entry_speed) ||
            current->cruise.entry_speed != planner_buffer.exit_speed ||
            !isfinite(current->cruise.exit_speed) || current->cruise.exit_speed < 0.0 ||
            !isfinite(current->cruise.nominal_speed) ||
            current->cruise.nominal_speed <= 0.0 ||
            current->cruise.entry_speed > current->cruise.nominal_speed ||
            current->cruise.exit_speed > current->cruise.nominal_speed)
            return false;
        exit_speed = current->cruise.exit_speed;
    } else if (planner_buffer.exit_speed != 0.0) {
        return false;
    }

    if (used > 1U) {
        motion_plan_segment_t* next =
            &planner_buffer.blocks[(planner_buffer.claim_index + 1U) &
                                (PLANNER_BUFFER_SIZE - 1U)];
        if ((unsigned int)next->type > (unsigned int)PLANNER_BLOCK_PROGRAM_FLOW ||
            (next->type == PLANNER_BLOCK_MOTION &&
            next->cruise.entry_speed != exit_speed) ||
            (next->type != PLANNER_BLOCK_MOTION && exit_speed != 0.0))
            return false;
    } else if (exit_speed != 0.0)
        return false;

    *destination = *current;
    planner_buffer.exit_speed = exit_speed;
    planner_buffer.claim_index++;
    return true;
}

uint8_t planner_buffer_count(void){
    uint32_t used = planner_buffer.write_index - planner_buffer.read_index;
    return (uint8_t)used;
}

bool planner_buffer_position(float position[AXIS_COUNT])
{
    if (position == NULL)
        return false;
    memcpy(position, planner_buffer.planned_position, sizeof(planner_buffer.planned_position));
    return true;
}

bool planner_buffer_restart(void)
{
    uint32_t used = planner_buffer.write_index - planner_buffer.claim_index;
    uint32_t total = planner_buffer.write_index - planner_buffer.read_index;

    if (used > total || total > PLANNER_BUFFER_SIZE)
        return false;

    planner_buffer.exit_speed = 0.0;
    if (used == 0U)
        return true;

    /* Re-run look-ahead over the unclaimed blocks with the last one as the addition. */
    uint32_t last_slot = (planner_buffer.write_index - 1U) & (PLANNER_BUFFER_SIZE - 1U);
    motion_plan_segment_t last = planner_buffer.blocks[last_slot];

    planner_buffer.write_index--;
    bool ok = planner_recalculate(&last);
    planner_buffer.write_index++;
    if (ok)
        planner_buffer.blocks[last_slot] = last;
    return ok;
}

