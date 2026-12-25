#ifndef KINEMATICS_H
#define KINEMATICS_H

#include "globals.h"

/** Return the DDS increment at a completed master-step position in a ramp. */
uint32_t dds_at_step(uint32_t start_dds, uint32_t end_dds,
                     uint32_t completed_steps, uint32_t ramp_steps);

/** Calculate the initial AVR446 delay in 16-bit timer ticks.
 * Acceleration is expressed in steps per second squared. On failure,
 * initial_delay is unchanged.
 */
bool KINEMATICS_CalculateInitialDelay(uint32_t timer_frequency,
                                      double acceleration,
                                      uint16_t* initial_delay);

#endif // KINEMATICS_H