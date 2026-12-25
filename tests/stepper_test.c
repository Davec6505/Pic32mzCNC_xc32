#include "stepper.h"
#include "kinematics.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

int main(void)
{
    stepper_interpolation_t interpolation;
    uint8_t axes = 0U;
    assert(STEPPER_InterpolationInitialize(&interpolation, AXIS_X, 10U, AXIS_Y, 5U));
    unsigned int x_steps = 0U, y_steps = 0U;
    for (unsigned int i = 0; i < 10U; i++) {
        assert(STEPPER_InterpolationNext(&interpolation, &axes) ==
               STEPPER_INTERPOLATION_STEP);
        if (bit_istrue(axes, bit(AXIS_X))) x_steps++;
        if (bit_istrue(axes, bit(AXIS_Y))) y_steps++;
    }
    assert(x_steps == 10U && y_steps == 5U);
    axes = 0U;
    assert(STEPPER_InterpolationNext(&interpolation, &axes) ==
           STEPPER_INTERPOLATION_COMPLETE);
    assert(axes == 0U);

    assert(STEPPER_InterpolationInitialize(&interpolation, AXIS_Z, 0U, AXIS_A, 3U));
    for (unsigned int i = 0; i < 3U; i++) {
        assert(STEPPER_InterpolationNext(&interpolation, &axes) ==
               STEPPER_INTERPOLATION_STEP);
        assert(axes == bit(AXIS_A));
    }
    assert(!STEPPER_InterpolationInitialize(&interpolation, AXIS_X, 0U, AXIS_Y, 0U));
    assert(!STEPPER_InterpolationInitialize(&interpolation, AXIS_X, 1U, AXIS_X, 1U));
    assert(STEPPER_InterpolationNext(NULL, &axes) == STEPPER_INTERPOLATION_ERROR);
    interpolation.error = INT64_MAX;
    assert(STEPPER_InterpolationNext(&interpolation, &axes) == STEPPER_INTERPOLATION_ERROR);

    for (uint32_t a = 0U; a <= 12U; a++) {
        for (uint32_t b = 0U; b <= 12U; b++) {
            if (a == 0U && b == 0U) continue;
            assert(STEPPER_InterpolationInitialize(&interpolation, AXIS_X, a, AXIS_A, b));
            uint32_t count_a = 0U, count_b = 0U;
            while (STEPPER_InterpolationNext(&interpolation, &axes) ==
                   STEPPER_INTERPOLATION_STEP) {
                if (bit_istrue(axes, bit(AXIS_X))) count_a++;
                if (bit_istrue(axes, bit(AXIS_A))) count_b++;
            }
            assert(count_a == a && count_b == b);
        }
    }

    uint16_t initial_delay = 0;
    assert(KINEMATICS_CalculateInitialDelay(781250U, 16000.0, &initial_delay));
    assert(initial_delay == 5905U);
    initial_delay = 123U;
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 1.0, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 0.0, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, NAN, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(0U, 16000.0, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 16000.0, NULL));
    assert(initial_delay == 123U);

    stepper_ramp_t prepared = {0};
    assert(STEPPER_PrepareRamp(100U, 1000.0, 16000.0, 781250U, &prepared));
    assert(prepared.step_delay == 5905);
    assert(prepared.min_delay == 782);
    assert(prepared.decel_start == 69U);
    assert(prepared.decel_val == -31);
    assert(prepared.state == STEPPER_RAMP_ACCEL);
    stepper_ramp_t unchanged = prepared;
    assert(!STEPPER_PrepareRamp(0U, 1000.0, 16000.0, 781250U, &prepared));
    assert(!STEPPER_PrepareRamp(100U, 1.0, 16000.0, 781250U, &prepared));
    assert(!STEPPER_PrepareRamp(100U, 1000.0, 0.0, 781250U, &prepared));
    assert(!STEPPER_PrepareRamp(100U, NAN, 16000.0, 781250U, &prepared));
    assert(prepared.step_delay == unchanged.step_delay);
    assert(prepared.decel_start == unchanged.decel_start);

    for (uint32_t count = 1U; count <= 200U; count++) {
        assert(STEPPER_PrepareRamp(count, 1000.0, 16000.0, 781250U, &prepared));
        for (uint32_t step = 1U; step < count; step++) {
            prepared.step_count = step;
            assert(STEPPER_AdvanceRamp(&prepared));
            assert(prepared.step_delay >= prepared.min_delay);
            assert(prepared.step_delay <= UINT16_MAX);
            if (prepared.state == STEPPER_RAMP_STOP)
                assert(step == count - 1U);
        }
    }

    stepper_ramp_t ramp = {
        .state = STEPPER_RAMP_ACCEL,
        .step_delay = 1000,
        .min_delay = 500,
        .accel_count = 1,
        .step_count = 1,
        .max_step_limit = 2,
        .decel_start = 5,
        .decel_val = -3
    };

    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.step_delay == 778);
    assert(ramp.accel_count == 2);
    assert(ramp.remainder == 2);
    assert(ramp.state == STEPPER_RAMP_ACCEL);

    ramp.step_count = 3;
    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.state == STEPPER_RAMP_RUN);

    ramp.step_count = 5;
    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.step_delay == 500);
    assert(ramp.state == STEPPER_RAMP_DECEL);
    assert(ramp.accel_count == -3);
    assert(ramp.remainder == 0);

    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.step_delay == 642);
    assert(ramp.state == STEPPER_RAMP_DECEL);
    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.state == STEPPER_RAMP_STOP);

    ramp.state = STEPPER_RAMP_ACCEL;
    ramp.accel_count = INT32_MAX;
    ramp.step_delay = 1000;
    assert(!STEPPER_AdvanceRamp(&ramp));
    assert(ramp.accel_count == INT32_MAX);
    assert(ramp.step_delay == 1000);
    assert(!STEPPER_AdvanceRamp(NULL));

    puts("Stepper ramp tests passed");
    return 0;
}
