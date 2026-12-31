#include "kinematics.h"

#include <math.h>

#define AVR446_INITIAL_DELAY_FACTOR 0.676


bool KINEMATICS_CalculateInitialDelay(uint32_t timer_frequency, double acceleration, uint32_t* initial_delay)
{
    if (initial_delay == NULL || timer_frequency == 0U ||
        !isfinite(acceleration) || acceleration <= 0.0)
        return false;

    double delay = AVR446_INITIAL_DELAY_FACTOR * (double)timer_frequency *
                    sqrt(2.0 / acceleration);
    if (!isfinite(delay) || delay <= 0.0 || delay > (double)INT32_MAX)
        return false;

    *initial_delay = (int32_t)ceil(delay);
    return true;
}

bool KINEMATICS_PrepareRamp(uint32_t steps, double step_rate, double acceleration, uint32_t timer_frequency, stepper_ramp_t* ramp)
{
    if (ramp == NULL || steps == 0U || timer_frequency == 0U ||
        !isfinite(step_rate) || step_rate <= 0.0 ||
        !isfinite(acceleration) || acceleration <= 0.0)
        return false;

    double minimum_delay = ceil((double)timer_frequency / step_rate);
    uint32_t initial_delay;
    if (!isfinite(minimum_delay) || minimum_delay < 1.0 ||
        minimum_delay > INT32_MAX ||
        !KINEMATICS_CalculateInitialDelay(timer_frequency, acceleration,
                                            &initial_delay) || initial_delay > INT32_MAX)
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
    next.state = next.step_delay == next.min_delay ? RUN :   ACCEL;
    next.accel_count = 0;
    next.max_step_limit = max_step_limit;
    next.decel_start = steps - decel_steps;
    next.decel_val = -(int32_t)decel_steps;

    /** Handle the special case where there is only one step */
    if (steps == 1U) {
        next.state = DECEL;
        next.accel_count = -1;
        next.decel_start = 0U;
        next.decel_val = -1;
    }

    *ramp = next;
    return true;
}