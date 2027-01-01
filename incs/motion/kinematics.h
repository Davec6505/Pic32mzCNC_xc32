#ifndef KINEMATICS_H
#define KINEMATICS_H

#include "stepper.h"

typedef struct {
    double peak_step_rate;
    double accel_steps;
    double cruise_steps;
    double decel_steps;
} kinematics_profile_t;

/** Calculate a continuous, acceleration-limited profile in master steps.
 * @param steps is the total number of steps to move.
 * @param step_rate is the desired step rate in steps per second.
 * @param entry_step_rate is the step rate at the start of the ramp.
 * @param exit_step_rate is the step rate at the end of the ramp.
 * @param acceleration is expressed in steps per second squared.
 * @param profile is the calculated kinematics profile.
 * @returns failure, profile is unchanged. This does not prepare timer intervals.
 */
bool KINEMATICS_CalculateProfile(uint32_t steps, double step_rate,
                                double entry_step_rate, double exit_step_rate,
                                double acceleration, kinematics_profile_t* profile);

/** Calculate the initial delay for a stepper ramp based on acceleration.
 * @param timer_frequency is the frequency of the timer in Hz.
 * @param acceleration is expressed in steps per second squared.
 * @param initial_delay is the calculated initial delay in timer ticks.
 * @returns failure, initial_delay is unchanged.
 */
bool KINEMATICS_CalculateInitialDelay(uint32_t timer_frequency,
                                    double acceleration,
                                    uint32_t* initial_delay);

/** Prepare a stepper ramp for motion.
 * @param steps is the total number of steps to move.
 * @param step_rate is the desired step rate in steps per second.
 * @param acceleration is expressed in steps per second squared.
 * @param timer_frequency is the frequency of the timer in Hz.
 * @param ramp is the stepper ramp to be prepared.
 * @returns failure, ramp is unchanged.
 */
bool KINEMATICS_PrepareRamp(uint32_t steps, double step_rate,
                        double acceleration, uint32_t timer_frequency,
                        stepper_ramp_t* ramp);

/** Prepare a stepper ramp for motion with specified entry and exit step rates.
 * Supports legacy rest-to-rest ramps and feasible boundary-rate profiles within
 * the timer and fixed-point limits. Unsupported inputs are rejected.
 * @param steps is the total number of steps to move.
 * @param step_rate is the desired step rate in steps per second.
 * @param entry_step_rate is the step rate at the start of the ramp.
 * @param exit_step_rate is the step rate at the end of the ramp.
 * @param acceleration is expressed in steps per second squared.
 * @param timer_frequency is the frequency of the timer in Hz.
 * @param ramp is the stepper ramp to be prepared.
 * @returns failure, ramp is unchanged.
 */
bool KINEMATICS_PrepareRampWithBoundaryRates(uint32_t steps, double step_rate, double entry_step_rate,
                                            double exit_step_rate, double acceleration, 
                                            uint32_t timer_frequency, stepper_ramp_t* ramp);


bool KINEMATICS_CalculateVirtualSteps(double step_rate, double acceleration, double* virtual_steps);                                           

/** Calculate the entry delay for a stepper ramp.
 * @param timer_frequency is the frequency of the timer in Hz.
 * @param entry_step_rate is the step rate at the start of the ramp.
 * @param acceleration is expressed in steps per second squared.
 * @param entry_delay is the calculated entry delay in timer ticks.
 * @returns failure, entry_delay is unchanged.
 */
bool KINEMATICS_CalculateEntryDelay(uint32_t timer_frequency, double entry_step_rate, double acceleration, uint32_t* entry_delay);

#endif // KINEMATICS_H