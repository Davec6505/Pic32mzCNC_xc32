#include "kinematics.h"

#include <assert.h>
#include <float.h>
#include <math.h>


/**
 * 1: Planner recieves the move and determines it geometry and limits.
 * 2: Kinematics calculates the speed profile using the move and its limits.
 * 3: Planner then stores the calculated joint movements for execution in the queue.
 * 4: Stepper uses the plan to execute the joint movements.
 * 
 * Unit tests for the kinematics module
 * 5: What does one speed profile need?
 *  5.1: Maximum speed
 *  5.2: Acceleration speed/distance
 *  5.3: Cruise speed/distance
 *  5.4: Direction (optional)
 *  5.5: Time (optional)
 *  5.6: Distance (optional)
 */

 int main(void) {
    uint32_t initial_delay = 0;
    assert(KINEMATICS_CalculateInitialDelay(781250U, 16000.0, &initial_delay));
    assert(initial_delay == 5905U);
    initial_delay = 123U;
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 0.00000001, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 0.0, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, NAN, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(0U, 16000.0, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 16000.0, NULL));
    assert(initial_delay == 123U);

    double virtual_steps = -1.0;
    assert(KINEMATICS_CalculateVirtualSteps(1000.0, 10000.0, &virtual_steps));
    assert(virtual_steps == 50.0);
    assert(KINEMATICS_CalculateVirtualSteps(1500.0, 10000.0, &virtual_steps));
    assert(virtual_steps == 112.5);
    assert(KINEMATICS_CalculateVirtualSteps(0.0, 10000.0, &virtual_steps));
    assert(virtual_steps == 0.0);

    virtual_steps = 123.0;
    assert(!KINEMATICS_CalculateVirtualSteps(-1.0, 10000.0, &virtual_steps));
    assert(!KINEMATICS_CalculateVirtualSteps(NAN, 10000.0, &virtual_steps));
    assert(!KINEMATICS_CalculateVirtualSteps(1000.0, 0.0, &virtual_steps));
    assert(!KINEMATICS_CalculateVirtualSteps(DBL_MAX, 1.0, &virtual_steps));
    assert(!KINEMATICS_CalculateVirtualSteps(1000.0, 10000.0, NULL));
    assert(virtual_steps == 123.0);

    uint32_t entry_delay = 0U;
    assert(KINEMATICS_CalculateEntryDelay(6250000U, 1000.0, 10000.0, &entry_delay));
    assert(entry_delay == 6220U);
    assert(KINEMATICS_CalculateEntryDelay(6250000U, 100.0, 10000.0, &entry_delay));
    assert(entry_delay == 45754U);
    assert(KINEMATICS_CalculateEntryDelay(6250000U, 0.0, 10000.0, &entry_delay));
    assert(entry_delay == (uint32_t)ceil(6250000.0 * sqrt(2.0 / 10000.0)));
    entry_delay = 123U;
    assert(!KINEMATICS_CalculateEntryDelay(6250000U, -1.0, 10000.0, &entry_delay));
    assert(!KINEMATICS_CalculateEntryDelay(6250000U, NAN, 10000.0, &entry_delay));
    assert(!KINEMATICS_CalculateEntryDelay(6250000U, 1000.0, 0.0, &entry_delay));
    assert(!KINEMATICS_CalculateEntryDelay(0U, 1000.0, 10000.0, &entry_delay));
    assert(!KINEMATICS_CalculateEntryDelay(6250000U, DBL_MAX, 1.0, &entry_delay));
    assert(!KINEMATICS_CalculateEntryDelay(6250000U, 1000.0, 10000.0, NULL));
    assert(entry_delay == 123U);

    kinematics_profile_t profile = {0};
    assert(KINEMATICS_CalculateProfile(3000U, 500.0, 100.0, 200.0,
                                        100.0, &profile));
    assert(profile.peak_step_rate == 500.0);
    assert(fabs(profile.accel_steps - 1200.0) < 0.000001);
    assert(fabs(profile.decel_steps - 1050.0) < 0.000001);
    assert(fabs(profile.cruise_steps - 750.0) < 0.000001);

    assert(KINEMATICS_CalculateProfile(1000U, 500.0, 100.0, 200.0,
                                        100.0, &profile));
    assert(fabs(profile.peak_step_rate - sqrt(125000.0)) < 0.000001);
    assert(fabs(profile.accel_steps - 575.0) < 0.000001);
    assert(fabs(profile.decel_steps - 425.0) < 0.000001);
    assert(profile.cruise_steps == 0.0);
    assert(fabs(sqrt(100.0 * 100.0 + 200.0 * profile.accel_steps) -
                profile.peak_step_rate) < 0.000001);
    assert(fabs(sqrt(200.0 * 200.0 + 200.0 * profile.decel_steps) -
                profile.peak_step_rate) < 0.000001);

    assert(KINEMATICS_CalculateProfile(25U, 100.0, 100.0, 100.0,
                                        200.0, &profile));
    assert(profile.accel_steps == 0.0 && profile.decel_steps == 0.0);
    assert(profile.cruise_steps == 25.0 && profile.peak_step_rate == 100.0);

    assert(KINEMATICS_CalculateProfile(10U, 30.0, 10.0, 30.0,
                                        100.0, &profile));
    assert(profile.peak_step_rate == 30.0);
    assert(profile.accel_steps == 4.0);
    assert(profile.cruise_steps == 6.0);
    assert(profile.decel_steps == 0.0);

    assert(KINEMATICS_CalculateProfile(10U, 30.0, 30.0, 10.0,
                                        100.0, &profile));
    assert(profile.peak_step_rate == 30.0);
    assert(profile.accel_steps == 0.0);
    assert(profile.cruise_steps == 6.0);
    assert(profile.decel_steps == 4.0);

    assert(KINEMATICS_CalculateProfile(1U, 100.0, 10.0, 20.0,
                                        150.0, &profile));
    assert(fabs(profile.peak_step_rate - 20.0) < 0.000001);
    assert(fabs(profile.accel_steps - 1.0) < 0.000001);
    assert(profile.decel_steps == 0.0);
    assert(KINEMATICS_CalculateProfile(1U, 100.0, 20.0, 10.0,
                                        150.0, &profile));
    assert(profile.accel_steps == 0.0);
    assert(fabs(profile.decel_steps - 1.0) < 0.000001);

    profile.peak_step_rate = 123.0;
    profile.accel_steps = 456.0;
    assert(!KINEMATICS_CalculateProfile(10U, 1000.0, 0.0, 1000.0,
                                        100.0, &profile));
    assert(!KINEMATICS_CalculateProfile(1U, 100.0, 101.0, 0.0,
                                        100.0, &profile));
    assert(!KINEMATICS_CalculateProfile(1U, 100.0, -1.0, 0.0,
                                        100.0, &profile));
    assert(!KINEMATICS_CalculateProfile(1U, 100.0, NAN, 0.0,
                                        100.0, &profile));
    assert(!KINEMATICS_CalculateProfile(0U, 100.0, 0.0, 0.0,
                                        100.0, &profile));
    assert(!KINEMATICS_CalculateProfile(1U, 100.0, 0.0, 0.0,
                                        0.0, &profile));
    assert(!KINEMATICS_CalculateProfile(1U, DBL_MAX, DBL_MAX, 0.0,
                                        1.0, &profile));
    assert(!KINEMATICS_CalculateProfile(1U, 100.0, 0.0, 0.0,
                                        100.0, NULL));
    assert(profile.peak_step_rate == 123.0);
    assert(profile.accel_steps == 456.0);

    double fast_exit = sqrt(60000.0 * 60000.0 + 2.0 * 10000.0);
    assert(KINEMATICS_CalculateProfile(1U, fast_exit, 60000.0, fast_exit,
                                        10000.0, &profile));
    profile.peak_step_rate = 123.0;
    assert(!KINEMATICS_CalculateProfile(1U, fast_exit + 1.0, 60000.0,
                                            fast_exit + 1.0, 10000.0, &profile));
    assert(profile.peak_step_rate == 123.0);

    const uint32_t step_counts[] = {1U, 10U, 200U};
    for (unsigned int i = 0U; i < sizeof(step_counts) / sizeof(step_counts[0]); i++) {
        stepper_ramp_t expected;
        stepper_ramp_t ramp;
        assert(KINEMATICS_PrepareRamp(step_counts[i], 1000.0, 10000.0,
                                    6250000U, &expected));
        assert(KINEMATICS_PrepareRampWithBoundaryRates(
            step_counts[i], 1000.0, 0.0, 0.0, 10000.0, 6250000U, &ramp));
        assert(expected.mode == STEPPER_RAMP_LEGACY);
        assert(ramp.mode == STEPPER_RAMP_LEGACY);
        assert(ramp.state == expected.state);
        assert(ramp.step_delay == expected.step_delay);
        assert(ramp.min_delay == expected.min_delay);
        assert(ramp.accel_count == expected.accel_count);
        assert(ramp.decel_val == expected.decel_val);
        assert(ramp.remainder == expected.remainder);
        assert(ramp.step_count == expected.step_count);
        assert(expected.total_steps == step_counts[i]);
        assert(ramp.total_steps == step_counts[i]);
        assert(ramp.max_step_limit == expected.max_step_limit);
        assert(ramp.decel_start == expected.decel_start);
    }

    stepper_ramp_t ramp = {0};
    ramp.step_delay = 123;
    assert(!KINEMATICS_PrepareRampWithBoundaryRates(
        10U, 1000.0, 0.0, 0.0, 10000.0, 0U, &ramp));
    assert(ramp.step_delay == 123);

    assert(KINEMATICS_PrepareRampWithBoundaryRates(
        1U, 300.0, 300.0, 300.0, 100.0, 1000000U, &ramp));
    assert(ramp.mode == STEPPER_RAMP_LEGACY);
    assert(ramp.state == RUN);
    assert(ramp.step_delay == 3334 && ramp.min_delay == 3334);
    assert(ramp.total_steps == 1U && ramp.decel_start == 1U);
    assert(ramp.decel_val == 0);

    ramp.step_delay = 123;
    assert(!KINEMATICS_PrepareRampWithBoundaryRates(
        1U, 300.0, 300.0, 300.0, 100.0, 0U, &ramp));
    assert(ramp.step_delay == 123);

    double exit_rate = sqrt(1000.0 * 1000.0 + 2.0 * 10000.0 * 10.0);
    assert(KINEMATICS_PrepareRampWithBoundaryRates(
        10U, exit_rate, 1000.0, exit_rate, 10000.0, 6250000U, &ramp));
    assert(ramp.mode == STEPPER_RAMP_BOUNDARY_ACCEL && ramp.state == ACCEL);
    assert(ramp.total_steps == 10U && ramp.step_count == 0U);
    assert(ramp.virtual_index_q8 == 50U * STEPPER_RAMP_Q8_SCALE);
    assert(ramp.step_delay == 6220);
    for (uint32_t i = 0U; i < STEPPER_RAMP_STARTUP_STEPS; i++) {
        double start_rate = sqrt(1000.0 * 1000.0 + 2.0 * 10000.0 * i);
        double end_rate = sqrt(1000.0 * 1000.0 + 2.0 * 10000.0 * (i + 1U));
        double interval = 2.0 * 6250000.0 / (start_rate + end_rate);
        assert(fabs((double)ramp.startup_intervals_q8[i] /
                    STEPPER_RAMP_Q8_SCALE - interval) <=
                    1.0 / STEPPER_RAMP_Q8_SCALE);
    }

    ramp.step_delay = 123;
    assert(!KINEMATICS_PrepareRampWithBoundaryRates(
        10U, 2000.0, 1000.0, 2000.0, 10000.0, 6250000U, &ramp));
    assert(ramp.step_delay == 123);
    assert(!KINEMATICS_PrepareRampWithBoundaryRates(
        1U, 1000.0, 1000.0, 100.0, 10000.0, 6250000U, &ramp));
    assert(ramp.step_delay == 123);
    exit_rate = sqrt(5000000.0 * 5000000.0 + 2.0 * 1000.0 * 10.0);
    assert(!KINEMATICS_PrepareRampWithBoundaryRates(
        10U, exit_rate, 5000000.0, exit_rate, 1000.0, 6250000U, &ramp));
    assert(ramp.step_delay == 123);

    return 0;
 }