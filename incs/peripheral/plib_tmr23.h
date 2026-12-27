
#ifndef PLIB_TMR23_H
#define PLIB_TMR23_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "plib_tmr_common.h"
#include "globals.h"

// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility

    extern "C" {

#endif
// DOM-IGNORE-END

// *****************************************************************************
// *****************************************************************************
// Section: Data Types
// *****************************************************************************
// *****************************************************************************

// *****************************************************************************
// *****************************************************************************
// Section: Interface Routines
// *****************************************************************************
// *****************************************************************************


// *****************************************************************************
void TMR23_Initialize(void);

void TMR23_Start(void);

void TMR23_Stop(void);

void TMR23_PeriodSet(uint32_t period);

uint32_t TMR23_PeriodGet(void);

uint32_t TMR23_CounterGet(void);

uint32_t TMR23_FrequencyGet(void);

void TMR23_InterruptEnable(void);

void TMR23_InterruptDisable(void);

void TMR23_CallbackRegister( TMR_CALLBACK callback_fn, uintptr_t context );

void TMR23_InterruptHandler(void);

// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility

    }
#endif
// DOM-IGNORE-END

#endif /* PLIB_TMR23_H */
