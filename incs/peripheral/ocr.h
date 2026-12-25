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

/** Stop an axis timer and output compare channel, and disable its interrupt. */
bool OCR_StopAxis(E_AXIS axis);

/** Clear or enable the output-compare interrupt for one motion axis. */
bool OCR_ClearInterrupt(E_AXIS axis);
bool OCR_EnableInterrupt(E_AXIS axis);

#endif
