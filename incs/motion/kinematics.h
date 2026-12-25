#ifndef KINEMATICS_H
#define KINEMATICS_H

#include "globals.h"

/** Calculate the initial AVR446 delay in 16-bit timer ticks.
 * Acceleration is expressed in steps per second squared. On failure,
 * initial_delay is unchanged.
 */
bool KINEMATICS_CalculateInitialDelay(uint32_t timer_frequency,
                                      double acceleration,
                                      uint16_t* initial_delay);

#endif // KINEMATICS_H