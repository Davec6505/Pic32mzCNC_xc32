
#ifndef TMR4_H
#define TMR4_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#include "tmr_common.h"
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
void TMR4_Initialize(void);

void TMR4_Start(void);

void TMR4_Stop(void);

bool TMR4_IsRunning(void);

void TMR4_PeriodSet(uint16_t period);

uint16_t TMR4_PeriodGet(void);

uint16_t TMR4_CounterGet(void);

uint32_t TMR4_FrequencyGet(void);

void TMR4_InterruptEnable(void);

void TMR4_InterruptDisable(void);

void TMR4_CallbackRegister( TMR_CALLBACK callback_fn, uintptr_t context );

void TMR4_InterruptHandler(void);


// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility

    }
#endif
// DOM-IGNORE-END

#endif /* TMR4_H */
