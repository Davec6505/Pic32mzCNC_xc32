#ifndef KINEMATICS_H
#define KINEMATICS_H

#include "stepper.h"

/** Calculate the initial AVR446 delay in 16-bit timer ticks.
 * Acceleration is expressed in steps per second squared. On failure,
 * initial_delay is unchanged.
 */
bool KINEMATICS_CalculateInitialDelay(uint32_t timer_frequency,
                                      double acceleration,
                                      uint32_t* initial_delay);

/** Prepare a stepper ramp for motion.
 * Steps is the total number of steps to move.
 * Step_rate is the desired step rate in steps per second.
 * Acceleration is expressed in steps per second squared.
 * Timer_frequency is the frequency of the timer in Hz.
 * On failure, ramp is unchanged.
 */
bool KINEMATICS_PrepareRamp(uint32_t steps, double step_rate,
                         double acceleration, uint32_t timer_frequency,
                         stepper_ramp_t* ramp);

#endif // KINEMATICS_H