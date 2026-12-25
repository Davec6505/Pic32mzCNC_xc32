#ifndef TMR1_H
#define TMR1_H

#include <stdint.h>
#include <stddef.h>
#include "globals.h"

 /**
  * @brief Calculation for PR1 based on desired period and prescaler
  * PR1 = (DesiredPeriod * Fcy) / Prescaler - 1
  * For a 10 us period with a 50 MHz timer clock and prescaler of 1:
  * PR1 = (0.000010 * 50000000 / 1) - 1 = 499
  *
*/

/**
 * @brief Timer1 Pre-scaler values
 */
#define T1_USE_PRE_SCALER_1 1
#define T1_USE_PRE_SCALER_8 8
#define T1_USE_PRE_SCALER_64 64
#define T1_USE_PRE_SCALER_256 256


#define MS_DIV 1000UL
#define US_DIV 1000000UL
#define TMR1_PERIOD 10UL
#define TMR1MS (MS_DIV/TMR1_PERIOD)
#define TMR1US (US_DIV/TMR1_PERIOD)


#define TMR1_PR1 ((PBCLK3_FREQ / (TMR1US * T1_USE_PRE_SCALER_1))-1)



typedef void (*TMR1_CALLBACK)(uint32_t status, uintptr_t context);

// *****************************************************************************

typedef struct
{
    /*TMR1 callback function happens on Period match*/
    TMR1_CALLBACK callback_fn;
    /* - Client data (Event Context) that will be passed to callback */
    uintptr_t context;

}TMR1_TIMER_OBJECT;

/** Configure Timer1, its 10 us period, and its interrupt. */
void TMR1_Initialize(void);
/** Start Timer1. */
void TMR1_Start(void);
/** Stop Timer1. */
void TMR1_Stop(void);
/** Write the period register. The step-update period is intended to remain fixed. */
void TMR1_PeriodSet(uint16_t period);
/** Return the current period register value. */
uint16_t TMR1_PeriodGet(void);
/** Return the current Timer1 counter value. */
uint16_t TMR1_CounterGet(void);
/** Return the configured timer input clock after the prescaler, in Hz. */
uint32_t TMR1_FrequencyGet(void);
/** Return the configured update rate in Hz: input clock / (period + 1). */
double TMR1_UpdateFrequencyGet(void);
/** Enable the Timer1 interrupt. */
void TMR1_InterruptEnable(void);
/** Disable the Timer1 interrupt. */
void TMR1_InterruptDisable(void);
/** Clear the Timer1 interrupt and invoke the registered callback, if any. */
void TMR1_InterruptHandler(void);
/** Register the Timer1 interrupt callback and its context. */
void TMR1_CallbackRegister( TMR1_CALLBACK callback_fn, uintptr_t context );

#endif // TMR1_H