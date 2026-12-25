#ifndef OCR_H
#define OCR_H

#include "globals.h"

#define OCR_TIMER_PRESCALER 64U
#define OCR_TIMER_FREQUENCY (PBCLK3_FREQ / OCR_TIMER_PRESCALER)

void OCR_Initialize(void);

/** Arm one positive STEP pulse after the previous pulse has finished.
 * The caller controls direction, enable, pulse timing, and interrupt enable.
 */
bool OCR_ArmPulse(E_AXIS axis, uint16_t period_ticks, uint16_t pulse_ticks);

/** Start continuous master pulses with a fixed low interval between pulses. */
bool OCR_MasterTimingSupported(uint16_t min_period_ticks, uint16_t pulse_ticks);
bool OCR_StartMaster(E_AXIS axis, uint16_t period_ticks, uint16_t min_period_ticks,
                     uint16_t pulse_ticks);
/** Update the period while the master is in its low interval. */
bool OCR_UpdateMaster(E_AXIS axis, uint16_t period_ticks);
/** Arm a follower during the master's low interval. */
bool OCR_ArmFollower(E_AXIS master, E_AXIS follower, uint16_t pulse_ticks);
/** Check the follower pulse has finished and stop the master after its pulse. */
bool OCR_FollowerComplete(E_AXIS axis);
bool OCR_StopMasterAfterPulse(E_AXIS axis);

/** Stop an axis timer and output compare channel, and disable its interrupt. */
bool OCR_StopAxis(E_AXIS axis);

/** Clear or enable the output-compare interrupt for one motion axis. */
bool OCR_ClearInterrupt(E_AXIS axis);
bool OCR_EnableInterrupt(E_AXIS axis);

#endif
