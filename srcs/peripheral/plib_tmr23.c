
// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************


#include "../peripheral/plib_tmr23.h"



static volatile TMR_TIMER_OBJECT tmr23Obj;


void TMR23_Initialize(void)
{
    /* Disable Timer */
    T2CONCLR = _T2CON_ON_MASK;

    /*
    SIDL = 0
    TCKPS =0
    T32   = 1
    TCS = 0
    */
    T2CONSET = _T2CON_T32_MASK;//

    /* Clear counter */
    TMR2 = 0x0;
    TMR3 = 0x0;

    /*Set period */
    uint32_t N = 499U;
    PR2 = (uint16_t)(N & 0xFFFF);
    PR3 = (uint16_t)((N >> 16) & 0xFFFF);

    /* Enable TMR Interrupt */
    IPC3bits.T3IP = 5; // Set Timer2 interrupt priority (example value)
    IPC3bits.T3IS = 0; // Set Timer3 interrupt subpriority (example value)
    IEC0SET = _IEC0_T3IE_MASK;

}


void TMR23_Start(void)
{
    T2CONSET = _T2CON_ON_MASK;
}


void TMR23_Stop (void)
{
    T2CONCLR = _T2CON_ON_MASK;
}

void TMR23_PeriodSet(uint32_t period)
{
    PR2  = (uint16_t)(period & 0xFFFF);
    PR3 = (uint16_t)((period >> 16) & 0xFFFF);
}

uint32_t TMR23_PeriodGet(void)
{
    uint32_t period;
    period = ((uint32_t)PR3 << 16) | PR2;
    return period;
}

uint32_t TMR23_CounterGet(void)
{
    uint32_t count;
    count = ((uint32_t)TMR3 << 16) | TMR2;
    return count;
}


uint32_t TMR23_FrequencyGet(void)
{
    return (50000000);
}


void __attribute__((used)) TMR23_InterruptHandler (void)
{
    uint32_t status  = 0U;
    status = IFS0bits.T3IF;
    IFS0CLR = _IFS0_T3IF_MASK;

    if((tmr23Obj.callback_fn != NULL))
    {
        uintptr_t context = tmr23Obj.context;
        tmr23Obj.callback_fn(status, context);
    }
}


void TMR23_InterruptEnable(void)
{
    IEC0SET = _IEC0_T3IE_MASK;
}


void TMR23_InterruptDisable(void)
{
    IEC0CLR = _IEC0_T3IE_MASK;
}


void TMR23_CallbackRegister( TMR_CALLBACK callback_fn, uintptr_t context )
{
    /* Save callback_fn and context in local memory */
    tmr23Obj.callback_fn = callback_fn;
    tmr23Obj.context = context;
}
