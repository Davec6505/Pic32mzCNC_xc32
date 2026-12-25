#include "stepper.h"
#include "kinematics.h"

#include <math.h>

bool STEPPER_PrepareRamp(uint32_t steps, double step_rate,
                         double acceleration, uint32_t timer_frequency,
                         stepper_ramp_t* ramp)
{
    if (ramp == NULL || steps == 0U || timer_frequency == 0U ||
        !isfinite(step_rate) || step_rate <= 0.0 ||
        !isfinite(acceleration) || acceleration <= 0.0)
        return false;

    double minimum_delay = ceil((double)timer_frequency / step_rate);
    uint16_t initial_delay;
    if (!isfinite(minimum_delay) || minimum_delay < 1.0 ||
        minimum_delay > UINT16_MAX ||
        !KINEMATICS_CalculateInitialDelay(timer_frequency, acceleration,
                                          &initial_delay))
        return false;

    double speed_limit = floor(step_rate * step_rate / (2.0 * acceleration));
    if (!isfinite(speed_limit))
        return false;

    uint32_t max_step_limit;
    if (speed_limit < 1.0)
        max_step_limit = 1U;
    else if (speed_limit >= (double)steps)
        max_step_limit = steps;
    else
        max_step_limit = (uint32_t)speed_limit;

    uint32_t decel_steps = min(steps / 2U, max_step_limit);
    if (decel_steps > INT32_MAX)
        return false;

    stepper_ramp_t next = {0};
    next.min_delay = (int32_t)minimum_delay;
    next.step_delay = max((int32_t)initial_delay, next.min_delay);
    next.state = next.step_delay == next.min_delay ?
        STEPPER_RAMP_RUN : STEPPER_RAMP_ACCEL;
    next.accel_count = 1;
    next.max_step_limit = max_step_limit;
    next.decel_start = steps - decel_steps;
    next.decel_val = -(int32_t)decel_steps;
    *ramp = next;
    return true;
}

static bool stepper_calculate_delay(stepper_ramp_t* ramp)
{
    if (ramp->accel_count == INT32_MAX || ramp->step_delay <= 0)
        return false;

    int32_t count = ramp->accel_count + 1;
    int64_t numerator = (int64_t)ramp->step_delay * 2 + ramp->remainder;
    int64_t denominator = (int64_t)count * 4 + 1;
    int64_t delay = (int64_t)ramp->step_delay - numerator / denominator;
    int64_t remainder = numerator % denominator;

    if (delay <= 0 || delay > INT32_MAX ||
        remainder < INT32_MIN || remainder > INT32_MAX)
        return false;

    ramp->accel_count = count;
    ramp->step_delay = (int32_t)delay;
    ramp->remainder = (int32_t)remainder;
    return true;
}

bool STEPPER_AdvanceRamp(stepper_ramp_t* ramp)
{
    if (ramp == NULL)
        return false;

    stepper_ramp_t next = *ramp;
    switch (next.state) {
        case STEPPER_RAMP_STOP:
            break;
        case STEPPER_RAMP_ACCEL:
            if (next.min_delay <= 0 || !stepper_calculate_delay(&next))
                return false;
            if (next.step_delay <= next.min_delay)
                next.step_delay = next.min_delay;
            if (next.step_count > next.max_step_limit)
                next.state = STEPPER_RAMP_RUN;
            if (next.step_count >= next.decel_start) {
                next.accel_count = next.decel_val;
                next.remainder = 0;
                next.state = STEPPER_RAMP_DECEL;
            }
            break;
        case STEPPER_RAMP_RUN:
            if (next.min_delay <= 0)
                return false;
            next.step_delay = next.min_delay;
            if (next.step_count >= next.decel_start) {
                next.accel_count = next.decel_val;
                next.remainder = 0;
                next.state = STEPPER_RAMP_DECEL;
            }
            break;
        case STEPPER_RAMP_DECEL:
            if (!stepper_calculate_delay(&next))
                return false;
            if (next.accel_count >= -1)
                next.state = STEPPER_RAMP_STOP;
            break;
        default:
            return false;
    }

    *ramp = next;
    return true;
}

bool STEPPER_InterpolationInitialize(stepper_interpolation_t* interpolation,
                                     E_AXIS axis_a, uint32_t steps_a,
                                     E_AXIS axis_b, uint32_t steps_b)
{
    if (interpolation == NULL ||
        (unsigned int)axis_a >= AXIS_COUNT ||
        (unsigned int)axis_b >= AXIS_COUNT ||
        axis_a == axis_b || (steps_a == 0U && steps_b == 0U))
        return false;

    stepper_interpolation_t next;
    if (steps_a >= steps_b) {
        next.master_axis = axis_a;
        next.follower_axis = axis_b;
        next.master_steps = steps_a;
        next.follower_steps = steps_b;
    } else {
        next.master_axis = axis_b;
        next.follower_axis = axis_a;
        next.master_steps = steps_b;
        next.follower_steps = steps_a;
    }
    next.completed = 0U;
    next.error = 2 * ((int64_t)next.follower_steps - next.master_steps);
    *interpolation = next;
    return true;
}

stepper_interpolation_result_t STEPPER_InterpolationNext(
    stepper_interpolation_t* interpolation, uint8_t* axes)
{
    if (interpolation == NULL || axes == NULL ||
        (unsigned int)interpolation->master_axis >= AXIS_COUNT ||
        (unsigned int)interpolation->follower_axis >= AXIS_COUNT ||
        interpolation->master_axis == interpolation->follower_axis ||
        interpolation->master_steps == 0U ||
        interpolation->follower_steps > interpolation->master_steps ||
        interpolation->completed > interpolation->master_steps ||
        interpolation->error < -2 * (int64_t)interpolation->master_steps ||
        interpolation->error >= 2 * (int64_t)interpolation->master_steps)
        return STEPPER_INTERPOLATION_ERROR;

    if (interpolation->completed == interpolation->master_steps)
        return STEPPER_INTERPOLATION_COMPLETE;

    uint8_t next_axes = (uint8_t)bit(interpolation->master_axis);
    if (interpolation->error < 0) {
        interpolation->error += 2 * (int64_t)interpolation->follower_steps;
    } else {
        bit_true(next_axes, bit(interpolation->follower_axis));
        interpolation->error += 2 * ((int64_t)interpolation->follower_steps -
                                     interpolation->master_steps);
    }
    interpolation->completed++;
    *axes = next_axes;
    return STEPPER_INTERPOLATION_STEP;
}
