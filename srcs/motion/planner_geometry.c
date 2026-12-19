#include "planner.h"
#include <math.h>



/**
 * @brief Calculate the motion geometry for a given move.
 * @param start_position Starting position of the move.
 * @param target_position Target position of the move.
 * @param steps_per_unit Steps per unit for each axis.
 * @param geometry Pointer to the motion plan geometry to be filled.
 * @return planner_geometry_result_t value indicating the result of the calculation.
 */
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
