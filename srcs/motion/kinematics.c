#include "kinematics.h"

#include <float.h>
#include <math.h>

#define AVR446_INITIAL_DELAY_FACTOR 0.676

bool KINEMATICS_CalculateProfile(uint32_t steps, double step_rate,
                                 double entry_step_rate, double exit_step_rate,
                                 double acceleration, kinematics_profile_t* profile)
{
    if (profile == NULL || steps == 0U ||
        !isfinite(step_rate) || step_rate <= 0.0 ||
        !isfinite(entry_step_rate) || entry_step_rate < 0.0 ||
        !isfinite(exit_step_rate) || exit_step_rate < 0.0 ||
        entry_step_rate > step_rate || exit_step_rate > step_rate ||
        !isfinite(acceleration) || acceleration <= 0.0)
        return false;

    double denominator = 2.0 * acceleration;
    double entry_squared = entry_step_rate * entry_step_rate;
    double exit_squared = exit_step_rate * exit_step_rate;
    double required = fabs(entry_step_rate - exit_step_rate) *
                      (entry_step_rate + exit_step_rate) / denominator;
    double peak_squared = entry_squared * 0.5 + exit_squared * 0.5 +
                          acceleration * (double)steps;
    if (!isfinite(denominator) || !isfinite(entry_squared) ||
        !isfinite(exit_squared) || !isfinite(required) ||
        !isfinite(peak_squared))
        return false;

    double tolerance = 16.0 * DBL_EPSILON * fmax((double)steps, required);
    /* Close boundary speeds lose precision when their squared rates are subtracted. */
    double cancellation_tolerance = 16.0 * DBL_EPSILON *
                                    fmax(entry_squared, exit_squared) / denominator;
    tolerance = fmax(tolerance, fmin(cancellation_tolerance,
                                      sqrt(DBL_EPSILON) * (double)steps));
    if (required > (double)steps + tolerance)
        return false;

    kinematics_profile_t next;
    next.peak_step_rate = fmin(step_rate, sqrt(peak_squared));
    next.peak_step_rate = fmax(next.peak_step_rate,
                               fmax(entry_step_rate, exit_step_rate));
    next.accel_steps = (next.peak_step_rate - entry_step_rate) *
                       (next.peak_step_rate + entry_step_rate) / denominator;
    next.decel_steps = (next.peak_step_rate - exit_step_rate) *
                       (next.peak_step_rate + exit_step_rate) / denominator;
    if (!isfinite(next.peak_step_rate) || next.peak_step_rate <= 0.0 ||
        !isfinite(next.accel_steps) || !isfinite(next.decel_steps))
        return false;

    double total = next.accel_steps + next.decel_steps;
    if (!isfinite(total) || total > (double)steps + tolerance)
        return false;
    if (total > (double)steps) {
        double excess = total - (double)steps;
        if (next.decel_steps >= excess)
            next.decel_steps -= excess;
        else {
            next.accel_steps -= excess - next.decel_steps;
            next.decel_steps = 0.0;
        }
        total = (double)steps;
    }
    next.cruise_steps = (double)steps - total;
    *profile = next;
    return true;
}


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
    next.total_steps = steps;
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

static bool KINEMATICS_CalculateProfileInterval(
    const kinematics_profile_t* profile, uint32_t steps, uint32_t index,
    double entry_step_rate, double exit_step_rate, double acceleration,
    uint32_t timer_frequency, uint64_t* interval_q8)
{
    double position = (double)index;
    double end = position + 1.0;
    double decel_start = (double)steps - profile->decel_steps;
    double duration = 0.0;
    double phase_end = fmin(end, profile->accel_steps);
    if (position < phase_end) {
        double start_squared = entry_step_rate * entry_step_rate +
                               2.0 * acceleration * position;
        double end_squared = entry_step_rate * entry_step_rate +
                             2.0 * acceleration * phase_end;
        if (!isfinite(start_squared) || !isfinite(end_squared))
            return false;
        double denominator = sqrt(start_squared) + sqrt(end_squared);
        if (!isfinite(denominator) || denominator <= 0.0)
            return false;
        duration += 2.0 * (phase_end - position) / denominator;
        position = phase_end;
    }

    phase_end = fmin(end, decel_start);
    if (position < phase_end) {
        duration += (phase_end - position) / profile->peak_step_rate;
        position = phase_end;
    }

    if (position < end) {
        double start_squared = exit_step_rate * exit_step_rate +
                               2.0 * acceleration * ((double)steps - position);
        double end_squared = exit_step_rate * exit_step_rate +
                             2.0 * acceleration * ((double)steps - end);
        if (!isfinite(start_squared) || !isfinite(end_squared))
            return false;
        double denominator = sqrt(start_squared) + sqrt(end_squared);
        if (!isfinite(denominator) || denominator <= 0.0)
            return false;
        duration += 2.0 * (end - position) / denominator;
    }

    double interval = duration * (double)timer_frequency * STEPPER_RAMP_Q8_SCALE;
    if (!isfinite(interval) || interval < STEPPER_RAMP_Q8_SCALE ||
        interval > (double)INT32_MAX * STEPPER_RAMP_Q8_SCALE)
        return false;
    *interval_q8 = (uint64_t)floor(interval + 0.5);
    return true;
}


bool KINEMATICS_PrepareRampWithBoundaryRates(
    uint32_t steps, double step_rate, double entry_step_rate,
    double exit_step_rate, double acceleration, uint32_t timer_frequency,
    stepper_ramp_t* ramp)
{
    if (entry_step_rate == 0.0 && exit_step_rate == 0.0)
        return KINEMATICS_PrepareRamp(steps, step_rate, acceleration,
                                    timer_frequency, ramp);

    if (ramp == NULL || steps == 0U || timer_frequency == 0U ||
        !isfinite(step_rate) || step_rate <= 0.0 ||
        !isfinite(entry_step_rate) || entry_step_rate < 0.0 ||
        !isfinite(exit_step_rate) || exit_step_rate < 0.0 ||
        entry_step_rate > step_rate || exit_step_rate > step_rate ||
        !isfinite(acceleration) || acceleration <= 0.0)
        return false;

    kinematics_profile_t profile;
    if (!KINEMATICS_CalculateProfile(steps, step_rate, entry_step_rate,
                                      exit_step_rate, acceleration, &profile))
        return false;

    double minimum_delay = ceil((double)timer_frequency / profile.peak_step_rate);
    if (!isfinite(minimum_delay) || minimum_delay < 1.0 ||
        minimum_delay > INT32_MAX)
        return false;

    stepper_ramp_t next = {0};
    next.min_delay = (int32_t)minimum_delay;
    next.total_steps = steps;
    next.decel_start = steps;

    if (entry_step_rate == step_rate && exit_step_rate == step_rate) {
        next.state = RUN;
        next.step_delay = next.min_delay;
        *ramp = next;
        return true;
    }

    if (step_rate > (double)timer_frequency)
        return false;

    double virtual_steps;
    double virtual_end;
    if (!KINEMATICS_CalculateVirtualSteps(entry_step_rate, acceleration,
                                        &virtual_steps) ||
        !KINEMATICS_CalculateVirtualSteps(exit_step_rate, acceleration,
                                        &virtual_end) ||
        virtual_steps + (double)steps > (double)INT32_MAX - 1.0 ||
        virtual_end + (double)steps > (double)INT32_MAX - 1.0)
        return false;

    next.cruise_start = (uint32_t)ceil(profile.accel_steps);
    next.transition_step = UINT32_MAX;
    double full_steps = floor(profile.accel_steps);
    double partial_step = profile.accel_steps - full_steps;
    if (partial_step > 0.0 && full_steps < (double)steps) {
        next.transition_step = (uint32_t)full_steps;
        if (!KINEMATICS_CalculateProfileInterval(
                &profile, steps, next.transition_step, entry_step_rate,
                exit_step_rate, acceleration, timer_frequency,
                &next.transition_interval_q8))
            return false;
    }

    for (uint32_t i = 0U; i < STEPPER_RAMP_STARTUP_STEPS && i < steps; i++) {
        if (!KINEMATICS_CalculateProfileInterval(
                &profile, steps, i, entry_step_rate, exit_step_rate,
                acceleration, timer_frequency, &next.startup_intervals_q8[i]))
            return false;
    }

    next.mode = profile.decel_steps > 0.0 ? STEPPER_RAMP_BOUNDARY_DECEL :
                                           STEPPER_RAMP_BOUNDARY_ACCEL;
    if (next.mode == STEPPER_RAMP_BOUNDARY_DECEL) {
        double decel_start = (double)steps - profile.decel_steps;
        next.decel_start = (uint32_t)floor(decel_start);
        next.decel_full_start = (uint32_t)ceil(decel_start);
        next.decel_ending_start = steps > STEPPER_RAMP_STARTUP_STEPS ?
                                  steps - STEPPER_RAMP_STARTUP_STEPS : 0U;
        next.decel_virtual_end_q8 = (uint64_t)floor(
            virtual_end * STEPPER_RAMP_Q8_SCALE + 0.5);
        if (next.decel_start < next.decel_full_start &&
            !KINEMATICS_CalculateProfileInterval(
                &profile, steps, next.decel_start, entry_step_rate,
                exit_step_rate, acceleration, timer_frequency,
                &next.decel_transition_interval_q8))
            return false;
        for (uint32_t i = 0U; i < STEPPER_RAMP_STARTUP_STEPS; i++) {
            uint32_t index = next.decel_full_start + i;
            if (index < steps && !KINEMATICS_CalculateProfileInterval(
                    &profile, steps, index, entry_step_rate, exit_step_rate,
                    acceleration, timer_frequency,
                    &next.decel_startup_intervals_q8[i]))
                return false;
            index = next.decel_ending_start + i;
            if (index < steps && !KINEMATICS_CalculateProfileInterval(
                    &profile, steps, index, entry_step_rate, exit_step_rate,
                    acceleration, timer_frequency,
                    &next.decel_ending_intervals_q8[i]))
                return false;
        }
    }
    next.state = next.mode == STEPPER_RAMP_BOUNDARY_DECEL &&
                 next.decel_start == 0U ? DECEL :
                 next.cruise_start == 0U ? RUN : ACCEL;
    next.virtual_index_q8 = (uint64_t)floor(
        virtual_steps * STEPPER_RAMP_Q8_SCALE + 0.5);
    next.interval_q8 = next.startup_intervals_q8[0];
    uint64_t initial_delay = (next.interval_q8 + STEPPER_RAMP_Q8_SCALE - 1U) /
                             STEPPER_RAMP_Q8_SCALE;
    next.step_delay = max((int32_t)initial_delay, next.min_delay);

    *ramp = next;
    return true;
}

/**
 * The formula is speed² ÷ (2 × acceleration). The fractional result is important; 
 * we must not round it prematurely. This helper does not generate timer intervals yet 
 */
bool KINEMATICS_CalculateVirtualSteps(double step_rate, double acceleration, double* virtual_steps)
{
    if (virtual_steps == NULL ||
        !isfinite(step_rate) || step_rate < 0.0 ||
        !isfinite(acceleration) || acceleration <= 0.0)
        return false;

    double squared_rate = step_rate * step_rate;
    double denominator = 2.0 * acceleration;

    if (!isfinite(squared_rate) || !isfinite(denominator))
        return false;

    double count = squared_rate / denominator;

    if (!isfinite(count) || (step_rate > 0.0 && count == 0.0))
        return false;

    *virtual_steps = count;
    return true;
}


bool KINEMATICS_CalculateEntryDelay(uint32_t timer_frequency, double entry_step_rate, double acceleration, uint32_t* entry_delay)
{
    if (entry_delay == NULL || timer_frequency == 0U ||
        !isfinite(entry_step_rate) || entry_step_rate < 0.0 ||
        !isfinite(acceleration) || acceleration <= 0.0)
        return false;

    double end_rate_squared = entry_step_rate * entry_step_rate + 2.0 * acceleration;

    if (!isfinite(end_rate_squared) || end_rate_squared <= 0.0)
        return false;

    double end_rate = sqrt(end_rate_squared);
    double denominator = entry_step_rate + end_rate;
    if (end_rate < entry_step_rate || !isfinite(denominator))
        return false;

    double delay = ceil(2.0 * (double)timer_frequency / denominator);
    if (!isfinite(delay) || delay < 1.0 || delay > INT32_MAX)
        return false;

    *entry_delay = (uint32_t)delay;
    return true;
}