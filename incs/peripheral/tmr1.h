#ifndef TMR1_H
#define TMR1_H

#include <stdint.h>
#include <stddef.h>
#include "globals.h"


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

void TMR1_InterruptEnable(void);

void TMR1_InterruptDisable(void);

void TMR1_InterruptHandler(void);

void TMR1_CallbackRegister( TMR1_CALLBACK callback_fn, uintptr_t context );

#endif // TMR1_H