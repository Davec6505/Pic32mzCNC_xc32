#include "planner.h"
#include <math.h>





static double planner_dds_increment(double step_rate, double update_frequency)
{
    return step_rate * DDS_PHASE_MODULUS / update_frequency;
}


bool planner_step_rate_to_dds(double step_rate, double update_frequency, uint32_t* dds_increment)
{
    if (dds_increment == NULL ||
        !isfinite(step_rate) || step_rate <= 0.0 ||
        !isfinite(update_frequency) || update_frequency <= 0.0)
        return false;

    //double calculated =  step_rate * DDS_PHASE_MODULUS / update_frequency;
    double calculated = planner_dds_increment(step_rate, update_frequency);

    if (!isfinite(calculated) || calculated < DDS_MIN_ROUNDABLE_INCREMENT || calculated > (double)UINT32_MAX)
        return false;

    *dds_increment = (uint32_t)llround(calculated);
    return true;
}

planner_geometry_result_t planner_calculate_geometry(const float start_position[AXIS_COUNT],const float target_position[AXIS_COUNT],const float steps_per_unit[AXIS_COUNT], motion_plan_t* geometry)
{

    if (start_position == NULL || target_position == NULL ||
        steps_per_unit == NULL || geometry == NULL)
        return PLANNER_GEOMETRY_ERROR;

    int32_t axis_steps[AXIS_COUNT];
    uint32_t total_steps = 0U;

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {

        if (!isfinite(start_position[axis]) || !isfinite(steps_per_unit[axis]) || steps_per_unit[axis] <= 0.0f)
            return PLANNER_GEOMETRY_ERROR;

        if (!isfinite(target_position[axis] ))
            return PLANNER_GEOMETRY_INVALID_MOVE;

        double start_steps = round((double)start_position[axis] * steps_per_unit[axis]);
        double target_steps = round((double)target_position[axis] * steps_per_unit[axis]);

        if (!isfinite(start_steps) ||
            start_steps < INT32_MIN || start_steps > INT32_MAX)
            return PLANNER_GEOMETRY_ERROR;

        if (!isfinite(target_steps) ||
            target_steps < INT32_MIN || target_steps > INT32_MAX)
            return PLANNER_GEOMETRY_INVALID_MOVE;

        int64_t difference = (int64_t)target_steps - (int64_t)start_steps;

        if (difference < INT32_MIN || difference > INT32_MAX)
            return PLANNER_GEOMETRY_INVALID_MOVE;

        axis_steps[axis] = (int32_t)difference;

        uint32_t step_count = difference < 0 ?
            (uint32_t)(-difference) : (uint32_t)difference;

        if (step_count > total_steps)
            total_steps = step_count;

    }


    memcpy(geometry->axis_steps, axis_steps, sizeof(axis_steps));
    geometry->total_steps = total_steps;
    return PLANNER_GEOMETRY_OK;
}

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

bool planner_feed_below_dds_resolution(double step_rate, double update_frequency)
{
    double increment = planner_dds_increment(step_rate, update_frequency);

    return isfinite(increment) && increment < DDS_MIN_ROUNDABLE_INCREMENT;
}
