#include "planner.h"

#include <math.h>

#define DDS_PHASE_MODULUS 4294967296.0

#define DDS_SMOOTHSTEP_LUT_SIZE 256U

static const uint16_t dds_smoothstep_lut[DDS_SMOOTHSTEP_LUT_SIZE] = {
    0, 3, 12, 27, 48, 75, 107, 145, 189, 239, 294, 355, 422, 494, 571, 654,
    742, 835, 934, 1037, 1146, 1260, 1379, 1503, 1632, 1766, 1905, 2049, 2197, 2350, 2508, 2670,
    2837, 3009, 3185, 3365, 3550, 3739, 3932, 4130, 4332, 4538, 4748, 4962, 5180, 5402, 5628, 5858,
    6092, 6330, 6571, 6816, 7064, 7316, 7572, 7831, 8094, 8360, 8629, 8901, 9177, 9456, 9739, 10024,
    10312, 10604, 10898, 11195, 11495, 11798, 12104, 12412, 12724, 13037, 13354, 13673, 13994, 14318, 14644, 14973,
    15303, 15637, 15972, 16309, 16649, 16991, 17334, 17680, 18027, 18377, 18728, 19081, 19436, 19792, 20150, 20510,
    20871, 21234, 21598, 21964, 22331, 22699, 23068, 23439, 23811, 24184, 24558, 24933, 25309, 25686, 26064, 26442,
    26822, 27202, 27583, 27964, 28346, 28729, 29112, 29496, 29880, 30264, 30649, 31033, 31419, 31804, 32189, 32575,
    32960, 33346, 33731, 34116, 34502, 34886, 35271, 35655, 36039, 36423, 36806, 37189, 37571, 37952, 38333, 38713,
    39093, 39471, 39849, 40226, 40602, 40977, 41351, 41724, 42096, 42467, 42836, 43204, 43571, 43937, 44301, 44664,
    45025, 45385, 45743, 46099, 46454, 46807, 47158, 47508, 47855, 48201, 48544, 48886, 49226, 49563, 49898, 50232,
    50562, 50891, 51217, 51541, 51862, 52181, 52498, 52811, 53123, 53431, 53737, 54040, 54340, 54637, 54931, 55223,
    55511, 55796, 56079, 56358, 56634, 56906, 57175, 57441, 57704, 57963, 58219, 58471, 58719, 58964, 59205, 59443,
    59677, 59907, 60133, 60355, 60573, 60787, 60997, 61203, 61405, 61603, 61796, 61985, 62170, 62350, 62526, 62698,
    62865, 63027, 63185, 63338, 63486, 63630, 63769, 63903, 64032, 64156, 64275, 64389, 64498, 64601, 64700, 64793,
    64881, 64964, 65041, 65113, 65180, 65241, 65296, 65346, 65390, 65428, 65460, 65487, 65508, 65523, 65532, 65535
};


static planner_buffer_t planner_buffer;
/**
 * @brief Initialize the motion planner.
 */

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

    return true;
}


/**
 * @brief Calculate the DDS increment after completed master step events.
 * @param start_dds Starting DDS increment.
 * @param end_dds Ending DDS increment.
 * @param completed_steps Number of completed steps within the ramp.
 * @param ramp_steps Total number of steps in the ramp.
 * @return DDS increment for the next event.
 */
uint32_t planner_dds_at_step(uint32_t start_dds, uint32_t end_dds,
                             uint32_t completed_steps, uint32_t ramp_steps)
{
    if (ramp_steps == 0U || completed_steps >= ramp_steps)
        return end_dds;

    uint32_t index = (uint32_t)(((uint64_t)completed_steps *
        (DDS_SMOOTHSTEP_LUT_SIZE - 1U)) / ramp_steps);
    int64_t delta = (int64_t)end_dds - (int64_t)start_dds;
    int64_t adjustment = ((int64_t)dds_smoothstep_lut[index] * delta) / 65536LL;
    return (uint32_t)((int64_t)start_dds + adjustment);
}


/**
 * @brief Create a motion plan based on the given request.
 * @param plan Pointer to the motion plan segment to be filled.
 * @return true if the plan was successfully created, false otherwise.
 */
planner_result_t planner_create_plan(const gcode_motion_block* block, motion_plan_segment_t *plan, double update_frequency){
   double path_length;


   
    if (block == NULL || plan == NULL || !isfinite(update_frequency) || update_frequency <= 0.0)
        return PLANNER_RESULT_ERROR;

    float target_position[AXIS_COUNT];

    if (GCODE_CalculateMotionTarget(block, planner_buffer.planned_position, target_position) != NULL)
        return PLANNER_RESULT_ERROR;

    const CNC_Settings* settings = SETTINGS_GetCurrent();

    // Initialize candidate motion plan segment with default of 0 values.
    motion_plan_segment_t candidate = {0};

    if (!planner_calculate_geometry(planner_buffer.planned_position,target_position,settings->steps_per_mm,&candidate.cruise))
        return PLANNER_RESULT_ERROR;

    //G0 ||  G1
    if (block->modal.motion != G0 && block->modal.motion != G1)
        return PLANNER_RESULT_ERROR;

    //G1 with Feedrate
    if (block->modal.motion == G1 && (!isfinite(block->modal.feed_rate) || block->modal.feed_rate <= 0.0f))
        return PLANNER_RESULT_ERROR;

    if (candidate.cruise.total_steps == 0U) {
        memcpy(planner_buffer.planned_position, target_position, sizeof(planner_buffer.planned_position));
        return PLANNER_RESULT_NO_MOTION;
    }

    if (!planner_calculate_path_length(&candidate.cruise,settings->steps_per_mm,&path_length))
        return PLANNER_RESULT_ERROR;


    double max_step_rate;
    double max_step_acceleration;

    if (!planner_calculate_axis_limits(&candidate.cruise, settings,&max_step_rate, &max_step_acceleration))
        return PLANNER_RESULT_ERROR;

    double nominal_step_rate = max_step_rate;

    if (block->modal.motion == G1) { /* G1 */
        double feed_step_rate;

        if (!planner_calculate_feed_step_rate(block->modal.feed_rate, path_length, candidate.cruise.total_steps, &feed_step_rate))
            return PLANNER_RESULT_ERROR;

        nominal_step_rate = planner_limit_step_rate(feed_step_rate, max_step_rate);

        if (nominal_step_rate <= 0.0)
            return PLANNER_RESULT_ERROR;
    } else if (block->modal.motion != G0) { /* Not G0 */
        return PLANNER_RESULT_ERROR;
    }

    nominal_step_rate = planner_limit_step_rate(nominal_step_rate, update_frequency / DDS_MIN_TICKS_PER_STEP);

    if (!planner_step_rate_to_dds(nominal_step_rate, update_frequency,&candidate.cruise.nominal_step_rate_dds))
        return PLANNER_RESULT_ERROR;

    if (!isfinite(max_step_acceleration) || max_step_acceleration < 1.0 ||max_step_acceleration > (double)UINT32_MAX)
            return PLANNER_RESULT_ERROR;
    
    candidate.cruise.max_acceleration_steps_per_s2 = (uint32_t)max_step_acceleration;
    candidate.cruise.cruise_steps = candidate.cruise.total_steps;

    if (planner_buffer_count() >= PLANNER_BUFFER_SIZE)
        return PLANNER_RESULT_FULL;
    
    if (!planner_buffer_enqueue(&candidate))
        return PLANNER_RESULT_FULL;

    *plan = candidate;
    memcpy(planner_buffer.planned_position, target_position,sizeof(planner_buffer.planned_position));
    
    return PLANNER_RESULT_PLANNED;
}


/**
 * @brief Calculate the motion geometry for a given move.
 * @param start_position Starting position of the move.
 * @param target_position Target position of the move.
 * @param steps_per_unit Steps per unit for each axis.
 * @param geometry Pointer to the motion plan geometry to be filled.
 * @return true if the geometry was successfully calculated, false otherwise.
 */
bool planner_calculate_geometry(const float start_position[AXIS_COUNT],const float target_position[AXIS_COUNT],const float steps_per_unit[AXIS_COUNT], motion_plan_t* geometry)
{
    if (start_position == NULL || target_position == NULL ||
        steps_per_unit == NULL || geometry == NULL)
        return false;

    int32_t axis_steps[AXIS_COUNT];
    uint32_t total_steps = 0U;

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {

        if (!isfinite(start_position[axis]) || !isfinite(target_position[axis]) || !isfinite(steps_per_unit[axis]) || steps_per_unit[axis] <= 0.0f)
            return false;

        double start_steps = round((double)start_position[axis] * steps_per_unit[axis]);
        double target_steps = round((double)target_position[axis] * steps_per_unit[axis]);

        if (!isfinite(start_steps) || !isfinite(target_steps) ||
            start_steps < INT32_MIN || start_steps > INT32_MAX ||
            target_steps < INT32_MIN || target_steps > INT32_MAX)
            return false;

        int64_t difference = (int64_t)target_steps - (int64_t)start_steps;

        if (difference < INT32_MIN || difference > INT32_MAX)
            return false;

        axis_steps[axis] = (int32_t)difference;

        uint32_t step_count = difference < 0 ?
            (uint32_t)(-difference) : (uint32_t)difference;

        if (step_count > total_steps)
            total_steps = step_count;

    }


    memcpy(geometry->axis_steps, axis_steps, sizeof(axis_steps));
    geometry->total_steps = total_steps;
    return true;
}

/**
 * @brief Calculate the path length of a motion plan.
 *
 * @param geometry Pointer to the motion plan geometry.
 * @param steps_per_unit Steps per unit for each axis.
 * @param path_length Pointer to the variable to store the calculated path length.
 * @return true if the path length was successfully calculated, false otherwise.
 */
bool planner_calculate_path_length(const motion_plan_t* geometry,const float steps_per_unit[AXIS_COUNT], double* path_length)
{
    if (geometry == NULL || steps_per_unit == NULL || path_length == NULL)
        return false;

    double length = 0.0;

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        if (!isfinite(steps_per_unit[axis]) || steps_per_unit[axis] <= 0.0f)
            return false;

        double distance = (double)geometry->axis_steps[axis] / (double)steps_per_unit[axis];
        length = hypot(length, distance);
    }

    if (!isfinite(length) || length <= 0.0)
        return false;

    *path_length = length;
    return true;
}

/**
 * @brief Calculate the axis limits for a motion plan.
 *
 * @param geometry Pointer to the motion plan geometry.
 * @param settings Pointer to the CNC settings.
 * @param max_step_rate Pointer to the variable to store the maximum step rate.
 * @param max_step_acceleration Pointer to the variable to store the maximum step acceleration.
 * @return true if the axis limits were successfully calculated, false otherwise.
 */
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


bool planner_calculate_feed_step_rate(float feed_rate, double path_length,
                                      uint32_t total_steps, double* step_rate)
{
    if (step_rate == NULL || !isfinite(feed_rate) || feed_rate <= 0.0f ||
        !isfinite(path_length) || path_length <= 0.0 || total_steps == 0U)
        return false;

    double calculated = ((double)feed_rate / 60.0) *
                        (double)total_steps / path_length;

    if (!isfinite(calculated) || calculated <= 0.0)
        return false;

    *step_rate = calculated;
    return true;
}

double planner_limit_step_rate(double requested_step_rate,double axis_limit)
{
    if (!isfinite(requested_step_rate) || requested_step_rate <= 0.0 ||
        !isfinite(axis_limit) || axis_limit <= 0.0)
        return 0.0;

    return min(requested_step_rate, axis_limit);
}

/**
 * @brief Enqueue a motion plan into the planner buffer.
 * @param plan Pointer to the motion plan to enqueue.
 * @return true if the plan was successfully enqueued, false otherwise.
 */
bool planner_buffer_enqueue(const motion_plan_segment_t *plan){
    if (plan == NULL) {
        return false;
    }

    uint32_t used = planner_buffer.write_index - planner_buffer.read_index;
    if (used >= PLANNER_BUFFER_SIZE) {
        return false; // Buffer is full
    }

    uint32_t slot = planner_buffer.write_index & (PLANNER_BUFFER_SIZE - 1U);
    planner_buffer.blocks[slot] = *plan;
    planner_buffer.write_index++;

    return true;
}

/**
 * @brief Peek at a motion plan in the planner buffer without dequeuing it.
 * @param offset Offset from the current read index.
 * @param plan Pointer to the motion plan pointer to be filled.
 * @return true if the plan was successfully peeked, false otherwise.
 */
bool planner_buffer_peek(uint32_t offset, motion_plan_segment_t **plan){
    if (plan == NULL || offset >= planner_buffer_count()) {
        return false; // Offset out of range
    }

    uint32_t slot =
        (planner_buffer.read_index + offset) & (PLANNER_BUFFER_SIZE - 1U);
    *plan = &planner_buffer.blocks[slot];

    return true;
}

bool planner_step_rate_to_dds(double step_rate, double update_frequency, uint32_t* dds_increment)
{
    if (dds_increment == NULL ||
        !isfinite(step_rate) || step_rate <= 0.0 ||
        !isfinite(update_frequency) || update_frequency <= 0.0)
        return false;

    double calculated =  step_rate * DDS_PHASE_MODULUS / update_frequency;

    if (!isfinite(calculated) || calculated < 0.5 || calculated > (double)UINT32_MAX)
        return false;

    *dds_increment = (uint32_t)llround(calculated);
    return true;
}

/**
 * @brief Dequeue a motion plan from the planner buffer.
 * @param destination Pointer to the motion plan to be filled with the dequeued plan.
 * @return true if the plan was successfully dequeued, false otherwise.
 */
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

/**
 * @brief Get the number of motion plans currently in the planner buffer.
 * @return Number of motion plans in the buffer.
 */
uint8_t planner_buffer_count(void){
    uint32_t used = planner_buffer.write_index - planner_buffer.read_index;
    return (uint8_t)used;
}

