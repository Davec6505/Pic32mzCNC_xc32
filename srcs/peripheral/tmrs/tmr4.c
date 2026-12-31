
// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************


#include "tmr4.h"

/*
 *  Period = (PR4 + 1) * Prescaler / PBCLK
 *      = (499 + 1) * 1 / 50,000,000
 *      = 500 / 50,000,000
 *      = 0.00001 s = 10 μs
*/

static volatile TMR_TIMER_OBJECT tmr4Obj;


void TMR4_Initialize(void)
{
    /* Disable Timer */
    T4CON = 0x0;

    /*
    SIDL = 0
    TCKPS =1 ⁂ 1:8 pre scaler
    T32   = 0
    TCS = 0
    */
    T4CONSET = 0x30;

    /* Clear counter */
    TMR4 = 0x0;

    /*Set period 10us */
    PR4 = 62U;

    /* Enable TMR Interrupt */
    IPC4bits.T4IP = 6; // Set interrupt priority to 5
    IPC4bits.T4IS = 0; // Set interrupt subpriority to 0
    IEC0SET = _IEC0_T4IE_MASK;
    IFS0CLR = _IFS0_T4IF_MASK;

}


void TMR4_Start(void)
{
    TMR4 = 0U;
    IFS0CLR = _IFS0_T4IF_MASK;
    T4CONSET = _T4CON_ON_MASK;
}


void TMR4_Stop (void)
{
    T4CONCLR = _T4CON_ON_MASK;
}

bool TMR4_IsRunning(void)
{
    return bit_istrue(T4CON, _T4CON_ON_MASK);
}

void TMR4_PeriodSet(uint16_t period)
{
    PR4  = period;
}

uint16_t TMR4_PeriodGet(void)
{
    return (uint16_t)PR4;
}

uint16_t TMR4_CounterGet(void)
{
    return (uint16_t)(TMR4);
}


uint32_t TMR4_FrequencyGet(void)
{
    return (6250000);
}


void __attribute__((used)) TMR4_InterruptHandler (void)
{
    uint32_t status  = 0U;
    status = IFS0bits.T4IF;
    IFS0CLR = _IFS0_T4IF_MASK;

    if((tmr4Obj.callback_fn != NULL))
    {
        uintptr_t context = tmr4Obj.context;
        tmr4Obj.callback_fn(status, context);
    }
}


void TMR4_InterruptEnable(void)
{
    IEC0SET = _IEC0_T4IE_MASK;
}


void TMR4_InterruptDisable(void)
{
    IEC0CLR = _IEC0_T4IE_MASK;
}


void TMR4_CallbackRegister( TMR_CALLBACK callback_fn, uintptr_t context )
{
    /* Save callback_fn and context in local memory */
    tmr4Obj.callback_fn = callback_fn;
    tmr4Obj.context = context;
}
