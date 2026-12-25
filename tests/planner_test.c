#include "planner.h"
#include "kinematics.h"

#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <tmr1.h>


static float captured_start[AXIS_COUNT];
static bool target_should_succeed;
static unsigned int settings_get_calls;
static float target_x_delta = 10.0f;


motion_target_result_t GCODE_CalculateMotionTarget( const gcode_motion_block* block, const float start_position[AXIS_COUNT],float target_position[AXIS_COUNT])
{
    (void)block;
    memcpy(captured_start, start_position, sizeof(captured_start));
    
    if (!target_should_succeed)
        return MOTION_TARGET_OFFSET_ERROR;

    memcpy(target_position, start_position, sizeof(captured_start));
    target_position[AXIS_X] += target_x_delta;
    return MOTION_TARGET_OK;

}

CNC_Settings* SETTINGS_GetCurrent(void)
{
    settings_get_calls++;
    static CNC_Settings settings = {
        .steps_per_mm = {80.0f, 80.0f, 3200.0f, 80.0f},
        .max_rate = {5000.0f, 5000.0f, 300.0f, 5000.0f},
        .acceleration = {5000.0f, 5000.0f, 200.0f, 500.0f}
    };
    return &settings;
}

int main(void)
{
    // Ramp endpoints, completed ramps, and zero-length ramps.
    assert(dds_at_step(10U, 100U, 0U, 20U) == 10U);
    assert(dds_at_step(10U, 100U, 20U, 20U) == 100U);
    assert(dds_at_step(10U, 100U, 21U, 20U) == 100U);
    assert(dds_at_step(10U, 100U, 0U, 0U) == 100U);
    assert(dds_at_step(7U, 7U, 15U, 20U) == 7U);

    // Intermediate values remain accurate for increasing and decreasing ramps.
    assert(dds_at_step(0U, 65536U, 128U, 255U) == 32960U);
    assert(dds_at_step(65536U, 0U, 128U, 255U) == 32576U);
    assert(dds_at_step(0U, 65536U, UINT32_MAX / 2U,
                               UINT32_MAX) == 32575U);
    assert(dds_at_step(0U, 65536U, UINT32_MAX - 1U,
                               UINT32_MAX) == 65532U);

    // Both ramp directions remain monotonic across the full DDS range.
    uint32_t ascending = 0U;
    uint32_t descending = UINT32_MAX;
    for (uint32_t step = 0; step <= 255U; step++) {
        uint32_t next_up = dds_at_step(0U, UINT32_MAX, step, 255U);
        uint32_t next_down = dds_at_step(UINT32_MAX, 0U, step, 255U);
        assert(next_up >= ascending);
        assert(next_down <= descending);
        ascending = next_up;
        descending = next_down;
    }
    assert(ascending == UINT32_MAX);
    assert(descending == 0U);


    // A target calculation failure leaves the output and queue untouched.
    float position[AXIS_COUNT] = {1.0f, 2.0f, 3.0f, 4.0f};
    motion_plan_segment_t plan = {0};

    assert(planner_buffer_init(position));
    gcode_motion_block block = {0};
    motion_plan_segment_t result = {0};
    result.cruise.total_steps = 123U;
    block.modal.feed_rate = 600.0f;

    assert(!planner_create_plan(&block, &result, 100000.0));
    assert(result.cruise.total_steps == 123U);

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        assert(captured_start[axis] == position[axis]);

    assert(settings_get_calls == 0U);

    // Invalid dwell durations do not alter the queue or output.
    gcode_motion_block dwell_block = {0};
    dwell_block.flags = GCODE_DWELL_ACTION;
    dwell_block.dwell_seconds = NAN;
    assert(planner_create_plan(&dwell_block, &result, 100000.0) ==
           PLANNER_RESULT_ERROR);
    dwell_block.dwell_seconds = INFINITY;
    assert(planner_create_plan(&dwell_block, &result, 100000.0) ==
           PLANNER_RESULT_ERROR);
    dwell_block.dwell_seconds = -1.0f;
    assert(planner_create_plan(&dwell_block, &result, 100000.0) ==
           PLANNER_RESULT_ERROR);
    assert(result.cruise.total_steps == 123U);
    assert(planner_buffer_count() == 0U);

    // A standalone dwell needs no feed even if G1 is the active mode.
    dwell_block.dwell_seconds = 0.125f;
    dwell_block.modal.motion = G1;
    assert(planner_create_plan(&dwell_block, &result, 100000.0) ==
           PLANNER_RESULT_PLANNED);
    assert(result.type == PLANNER_BLOCK_DWELL);
    assert(result.dwell_seconds == 0.125f);
    assert(planner_buffer_count() == 1U);
    assert(planner_buffer_init(position));


    // A valid rapid move uses the initialized position and is queued.
    target_should_succeed = true;
    target_x_delta = 10.0f;
    block.modal.motion = G0;
    assert(planner_create_plan(&block, &result, 100000.0) ==
           PLANNER_RESULT_PLANNED);
    assert(result.cruise.total_steps == 800U);
    assert(result.cruise.cruise_steps == 800U);
    assert(planner_buffer_count() == 1U);
    assert(fabsf(captured_start[AXIS_X] - position[AXIS_X]) < 0.00001f);

    assert(planner_buffer_init(position));
    result = (motion_plan_segment_t){0};
    result.cruise.total_steps = 123U;

    // Invalid feed and unsupported motion must not enqueue a plan.
    block.modal.motion = G1; /* for modal gcodes use defined constants */
    block.modal.feed_rate = 0.0f;
    target_x_delta = 10.0f;
    assert(planner_create_plan(&block, &result, 100000.0) ==  PLANNER_RESULT_INVALID_FEED);
    assert(result.cruise.total_steps == 123U);
    assert(planner_buffer_count() == 0U);
 
    block.modal.motion = G4;
    assert(planner_create_plan(&block, &result, 100000.0) ==
        PLANNER_RESULT_UNSUPPORTED_MOTION);
    assert(planner_buffer_count() == 0U);

    // A zero-step move advances the planned position for the next move.
    block.modal.motion = G0; /* for modal gcodes use defined constants */
    target_x_delta = 0.001f;
    assert(planner_create_plan(&block, &result, 100000.0) == PLANNER_RESULT_NO_MOTION);
    assert(planner_buffer_count() == 0U);
    assert(fabsf(captured_start[AXIS_X] - position[AXIS_X]) < 0.00001f);

    target_x_delta = 10.0f;
    assert(planner_create_plan(&block, &result, 100000.0) ==
           PLANNER_RESULT_PLANNED);
    assert(result.cruise.total_steps == 800U);
    assert(planner_buffer_count() == 1U);
    assert(fabsf(captured_start[AXIS_X] - 1.001f) < 0.00001f);

    // Repeated sub-step moves accumulate until a step boundary is crossed.
    assert(planner_buffer_init(position));
    result = (motion_plan_segment_t){0};

    target_x_delta = 0.001f;
    for (unsigned int i = 0; i < 6U; i++)
        assert(planner_create_plan(&block, &result, 100000.0) == PLANNER_RESULT_NO_MOTION);

    target_x_delta = 0.0f;
    assert(planner_create_plan(&block, &result, 100000.0) == PLANNER_RESULT_NO_MOTION);
    assert(fabsf(captured_start[AXIS_X] - 1.006f) < 0.00001f);

    float step_target[AXIS_COUNT];
    memcpy(step_target, captured_start, sizeof(step_target));
    step_target[AXIS_X] += 0.001f;

    motion_plan_t crossing = {0};
    assert(planner_calculate_geometry(captured_start, step_target, SETTINGS_GetCurrent()->steps_per_mm, &crossing)== PLANNER_GEOMETRY_OK);
    assert(crossing.axis_steps[AXIS_X] == 1);

    double crossing_length = 0.0;

    assert(planner_calculate_path_length(
    &crossing, SETTINGS_GetCurrent()->steps_per_mm, &crossing_length));
    assert(fabs(crossing_length - 0.0125) < 0.0000001);

        motion_plan_t four_axis = {
        .axis_steps = {800, -400, 3200, 160},
        .total_steps = 3200U
    };


    // Check feed conversion for a one-step move and four-axis path length.
    double crossing_rate = 0.0;
    assert(planner_calculate_feed_step_rate(
        600.0f, crossing_length, crossing.total_steps, &crossing_rate));
    assert(fabs(crossing_rate - 800.0) < 0.0001);

    double four_axis_length = 0.0;

    assert(planner_calculate_path_length(
        &four_axis, SETTINGS_GetCurrent()->steps_per_mm, &four_axis_length));
    assert(fabs(four_axis_length - sqrt(130.0)) < 0.0000001);

    // Invalid axis scaling leaves the path-length output unchanged.
    float invalid_steps[AXIS_COUNT] = {80.0f, 80.0f, 0.0f, 80.0f};
    four_axis_length = 123.0;

    assert(!planner_calculate_path_length(
        &four_axis, invalid_steps, &four_axis_length));
    assert(four_axis_length == 123.0);

    // An invalid G1 feed must not enqueue motion or advance the planned position.
    block.modal.motion = G1;
    block.modal.feed_rate = 0.0f;
    target_x_delta = 0.001f;
    assert(planner_create_plan(&block, &result, 100000.0) == PLANNER_RESULT_INVALID_FEED);
    assert(planner_buffer_count() == 0U);

    block.modal.motion = G0;
    target_x_delta = 0.0f;
    assert(planner_create_plan(&block, &result, 100000.0) == PLANNER_RESULT_NO_MOTION);
    assert(fabsf(captured_start[AXIS_X] - 1.006f) < 0.00001f);

    // Failed queue initialization preserves existing entries; valid input clears them.
    target_should_succeed = false;

    assert(planner_buffer_enqueue(&plan));

    assert(!planner_buffer_init(NULL));
    assert(planner_buffer_count() == 1U);

    position[AXIS_A] = NAN;
    assert(!planner_buffer_init(position));
    assert(planner_buffer_count() == 1U);

    position[AXIS_A] = 4.0f;
    assert(planner_buffer_init(position));
    assert(planner_buffer_count() == 0U);
    

    // Four-axis geometry and limits use the largest axis as the master.
    float start[AXIS_COUNT] = {1.0f, 2.0f, 0.0f, 0.0f};
    float target[AXIS_COUNT] = {11.0f, -3.0f, 0.0f, 2.0f};
    float steps_per_unit[AXIS_COUNT] = {80.0f, 80.0f, 3200.0f, 80.0f};
    motion_plan_t geometry = {0};

    assert(planner_calculate_geometry(start, target, steps_per_unit, &geometry)== PLANNER_GEOMETRY_OK);
    assert(geometry.axis_steps[AXIS_X] == 800);
    assert(geometry.axis_steps[AXIS_Y] == -400);
    assert(geometry.axis_steps[AXIS_Z] == 0);
    assert(geometry.axis_steps[AXIS_A] == 160);
    assert(geometry.total_steps == 800U);

    double max_step_rate;
    double max_step_acceleration;

    assert(planner_calculate_axis_limits(&geometry, SETTINGS_GetCurrent(),
                                         &max_step_rate, &max_step_acceleration));
    assert(fabs(max_step_rate - (20000.0 / 3.0)) < 0.0001);
    assert(fabs(max_step_acceleration - 200000.0) < 0.0001);

    // Invalid limits and empty geometry leave the limit outputs untouched.
    CNC_Settings invalid_settings = *SETTINGS_GetCurrent();
    invalid_settings.acceleration[AXIS_A] = 0.0f;
    max_step_rate = 123.0;
    max_step_acceleration = 456.0;

    assert(!planner_calculate_axis_limits(&geometry, &invalid_settings,
                                          &max_step_rate, &max_step_acceleration));
    assert(max_step_rate == 123.0);
    assert(max_step_acceleration == 456.0);

    motion_plan_t no_steps = {0};


    assert(!planner_calculate_axis_limits(&no_steps, SETTINGS_GetCurrent(),
                                          &max_step_rate, &max_step_acceleration));
    assert(max_step_rate == 123.0);
    assert(max_step_acceleration == 456.0);

    // Convert a valid feed to master steps per second.
    double feed_step_rate = 0.0;

    assert(planner_calculate_feed_step_rate(600.0f, 10.0, 800U, &feed_step_rate));
    assert(fabs(feed_step_rate - 800.0) < 0.0001);

    // Rounding absolute positions can cross a step boundary on a small move.
    start[AXIS_X] = 0.49f;
    target[AXIS_X] = 0.51f;
    steps_per_unit[AXIS_X] = 1.0f;

    assert(planner_calculate_geometry(start, target, steps_per_unit, &geometry)== PLANNER_GEOMETRY_OK);
    assert(geometry.axis_steps[AXIS_X] == 1);

    // Invalid targets do not overwrite the caller's geometry.
    target[AXIS_Y] = NAN;
    geometry.axis_steps[AXIS_X] = 123;
    geometry.total_steps = 456U;

    assert(planner_calculate_geometry(start, target, steps_per_unit, &geometry) == PLANNER_GEOMETRY_INVALID_MOVE);
    assert(geometry.axis_steps[AXIS_X] == 123);
    assert(geometry.total_steps == 456U);

    // The minimum signed step delta is valid, while the opposite oversized delta is not.
    target[AXIS_Y] = start[AXIS_Y];  // Clear the earlier NAN
    start[AXIS_X] = 0.0f;
    target[AXIS_X] = -2147483648.0f;

    assert(planner_calculate_geometry(start, target, steps_per_unit, &geometry)== PLANNER_GEOMETRY_OK);
    assert(geometry.axis_steps[AXIS_X] == INT32_MIN);
    assert(geometry.total_steps == 2147483648U);
    
    //test OVERSIZE move
    start[AXIS_X] = -2147483648.0f;
    target[AXIS_X] = 0.0f;
    assert(planner_calculate_geometry(start, target, steps_per_unit, &geometry) == PLANNER_GEOMETRY_INVALID_MOVE);

    //test bad starting data
    start[AXIS_X] = NAN;
    assert(planner_calculate_geometry(start, target, steps_per_unit, &geometry) ==
           PLANNER_GEOMETRY_ERROR);

    start[AXIS_X] = 0.0f;
    steps_per_unit[AXIS_X] = 0.0f;
    assert(planner_calculate_geometry(start, target, steps_per_unit, &geometry) ==
           PLANNER_GEOMETRY_ERROR);

    assert(planner_calculate_geometry(NULL, target, steps_per_unit, &geometry) ==
           PLANNER_GEOMETRY_ERROR);

    // Reject invalid feed conversion inputs and clamp rates to valid limits.
    assert(!planner_calculate_feed_step_rate(0.0f, 10.0, 800U, &feed_step_rate));
    assert(!planner_calculate_feed_step_rate(600.0f, 0.0, 800U,&feed_step_rate));
    assert(!planner_calculate_feed_step_rate(600.0f, 10.0, 0U, &feed_step_rate));
    assert(!planner_calculate_feed_step_rate(600.0f, 10.0, 800U,NULL));

    assert(planner_limit_step_rate(800.0, 6666.6666667) == 800.0);
    assert(fabs(planner_limit_step_rate(10000.0, 6666.6666667) - 6666.6666667) < 0.0001);
    assert(planner_limit_step_rate(0.0, 100.0) == 0.0);
    assert(planner_limit_step_rate(100.0, 0.0) == 0.0);
    assert(planner_limit_step_rate(NAN, 100.0) == 0.0);
    assert(planner_limit_step_rate(100.0, INFINITY) == 0.0);

    // DDS conversion checks the configured update rate and representable boundaries.
        uint32_t dds_increment = 0U;
    double update_frequency = (double)PBCLK3_FREQ / T1_USE_PRE_SCALER_1 / (TMR1_PR1 + 1U);
    
    assert(planner_step_rate_to_dds(800.0, update_frequency, &dds_increment));
    assert(dds_increment == 34359738U);

    dds_increment = 123U;
    assert(!planner_step_rate_to_dds(1.0, 17179869184.0, &dds_increment));
    assert(dds_increment == 123U);

    assert(planner_step_rate_to_dds(0.5, 4294967296.0, &dds_increment));
    assert(dds_increment == 1U);
    
    dds_increment = 123U;
    assert(!planner_step_rate_to_dds(update_frequency, update_frequency, &dds_increment));
    assert(dds_increment == 123U);
    
    assert(!planner_step_rate_to_dds(800.0, update_frequency, NULL));
    
    puts("Planner ramp tests passed");
    return 0;
}
