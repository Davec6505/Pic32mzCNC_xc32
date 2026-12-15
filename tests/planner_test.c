#include "planner.h"

#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <math.h>

int main(void)
{
    assert(planner_dds_at_step(10U, 100U, 0U, 20U) == 10U);
    assert(planner_dds_at_step(10U, 100U, 20U, 20U) == 100U);
    assert(planner_dds_at_step(10U, 100U, 21U, 20U) == 100U);
    assert(planner_dds_at_step(10U, 100U, 0U, 0U) == 100U);
    assert(planner_dds_at_step(7U, 7U, 15U, 20U) == 7U);

    assert(planner_dds_at_step(0U, 65536U, 128U, 255U) == 32960U);
    assert(planner_dds_at_step(65536U, 0U, 128U, 255U) == 32576U);
    assert(planner_dds_at_step(0U, 65536U, UINT32_MAX / 2U,
                               UINT32_MAX) == 32575U);
    assert(planner_dds_at_step(0U, 65536U, UINT32_MAX - 1U,
                               UINT32_MAX) == 65532U);

    uint32_t ascending = 0U;
    uint32_t descending = UINT32_MAX;
    for (uint32_t step = 0; step <= 255U; step++) {
        uint32_t next_up = planner_dds_at_step(0U, UINT32_MAX, step, 255U);
        uint32_t next_down = planner_dds_at_step(UINT32_MAX, 0U, step, 255U);
        assert(next_up >= ascending);
        assert(next_down <= descending);
        ascending = next_up;
        descending = next_down;
    }
    assert(ascending == UINT32_MAX);
    assert(descending == 0U);


    float position[AXIS_COUNT] = {1.0f, 2.0f, 3.0f, 4.0f};
    motion_plan_segment_t plan = {0};

    assert(planner_buffer_init(position));
    assert(planner_buffer_enqueue(&plan));

    assert(!planner_buffer_init(NULL));
    assert(planner_buffer_count() == 1U);

    position[AXIS_A] = NAN;
    assert(!planner_buffer_init(position));
    assert(planner_buffer_count() == 1U);

    position[AXIS_A] = 4.0f;
    assert(planner_buffer_init(position));
    assert(planner_buffer_count() == 0U);
    

    float start[AXIS_COUNT] = {1.0f, 2.0f, 0.0f, 0.0f};
    float target[AXIS_COUNT] = {11.0f, -3.0f, 0.0f, 2.0f};
    float steps_per_unit[AXIS_COUNT] = {80.0f, 80.0f, 3200.0f, 80.0f};
    motion_plan_t geometry = {0};

    assert(planner_calculate_geometry(start, target, steps_per_unit, &geometry));
    assert(geometry.axis_steps[AXIS_X] == 800);
    assert(geometry.axis_steps[AXIS_Y] == -400);
    assert(geometry.axis_steps[AXIS_Z] == 0);
    assert(geometry.axis_steps[AXIS_A] == 160);
    assert(geometry.total_steps == 800U);

    start[AXIS_X] = 0.49f;
    target[AXIS_X] = 0.51f;
    steps_per_unit[AXIS_X] = 1.0f;

    assert(planner_calculate_geometry(start, target, steps_per_unit, &geometry));
    assert(geometry.axis_steps[AXIS_X] == 1);

    target[AXIS_Y] = NAN;
    geometry.axis_steps[AXIS_X] = 123;
    geometry.total_steps = 456U;

    assert(!planner_calculate_geometry(start, target, steps_per_unit, &geometry));
    assert(geometry.axis_steps[AXIS_X] == 123);
    assert(geometry.total_steps == 456U);

    target[AXIS_Y] = start[AXIS_Y];  // Clear the earlier NAN
    start[AXIS_X] = 0.0f;
    target[AXIS_X] = -2147483648.0f;

    assert(planner_calculate_geometry(start, target, steps_per_unit, &geometry));
    assert(geometry.axis_steps[AXIS_X] == INT32_MIN);
    assert(geometry.total_steps == 2147483648U);

    start[AXIS_X] = -2147483648.0f;
    target[AXIS_X] = 0.0f;

    assert(!planner_calculate_geometry(start, target, steps_per_unit, &geometry));
    
    puts("Planner ramp tests passed");
    return 0;
}
