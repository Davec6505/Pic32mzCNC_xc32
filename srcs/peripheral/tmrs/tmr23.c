
// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************


#include "tmr23.h"



static volatile  TMR_TIMER_OBJECT tmr23Obj;


void TMR23_Initialize(void)
{
    /* Disable Timer */
    T2CON = 0X0;
    T3CON = 0X0;

    /*
    SIDL = 0
    TCKPS = 0x1 ⁂ 1:8
    T32   = 2
    TCS = 0
    */
    T2CONSET = 0x38; 

    /* Clear counter */
    TMR2 = 0x0;
    TMR3 = 0x0;

    /*Set period to 0*/
    PR2 = 0U;
    PR3 = 0U;

    /* Enable TMR3 Interrupt where Timer2 is used as part of 32-bit timer */
    IPC3bits.T3IP = 5; // Set Timer2 interrupt priority to 5
    IPC3bits.T3IS = 0; // Set Timer2 interrupt subpriority to 1 AND 10us tmr4 pulse will be sub 0

    IEC0SET = _IEC0_T3IE_MASK; // Enable Timer3 interrupt
    IFS0CLR = _IFS0_T3IF_MASK;
}


void TMR23_Start(void)
{
    TMR23_Stop();
    TMR2 = 0U;
    TMR3 = 0U;
    IFS0CLR = _IFS0_T3IF_MASK;
    T2CONSET = _T2CON_ON_MASK;
}


void TMR23_Stop(void)
{
    bool interrupt_enabled = bit_istrue(IEC0, _IEC0_T3IE_MASK);

    IEC0CLR = _IEC0_T3IE_MASK;
    T2CONCLR = _T2CON_ON_MASK;
    IFS0CLR = _IFS0_T3IF_MASK;

    if (interrupt_enabled)
        IEC0SET = _IEC0_T3IE_MASK;
}

bool TMR23_IsRunning(void)
{
    return bit_istrue(T2CON, _T2CON_ON_MASK);
}

bool TMR23_PeriodSet(uint32_t period)
{
    PR2  = period;
    if (!TMR23_IsRunning())
        return true;

    return TMR23_CounterGet() < period && IFS0bits.T3IF == 0U;
}

uint32_t TMR23_PeriodGet(void)
{
    return (uint32_t)PR2;
}

uint32_t TMR23_CounterGet(void)
{
    return (uint32_t)(TMR2);
}


uint32_t TMR23_FrequencyGet(void)
{
    return (6250000);
}


void __attribute__((used)) TIMER_23_InterruptHandler (void)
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