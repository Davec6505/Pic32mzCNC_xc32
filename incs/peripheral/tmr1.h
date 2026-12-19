#ifndef TMR1_H
#define TMR1_H

#include <stdint.h>
#include <stddef.h>
#include "globals.h"

 /**
  * @brief Calculation for PR1 based on desired period and prescaler
  * PR1 = (DesiredPeriod * Fcy) / Prescaler - 1
  * For example, for a 1ms period with Fcy = 50MHz and Prescaler = 64:
  * PR1 = ((0.01 * 50000000) / 64) - 1 = 7937- 1 ≈ 7936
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

void TMR1_Initialize(void);

void TMR1_Start(void);

void TMR1_Stop(void);

void TMR1_PeriodSet(uint16_t period);

uint16_t TMR1_PeriodGet(void);

uint16_t TMR1_CounterGet(void);

uint32_t TMR1_FrequencyGet(void);

double TMR1_UpdateFrequencyGet(void);

void TMR1_InterruptEnable(void);

void TMR1_InterruptDisable(void);

void TMR1_InterruptHandler(void);

void TMR1_CallbackRegister( TMR1_CALLBACK callback_fn, uintptr_t context );

#endif // TMR1_H