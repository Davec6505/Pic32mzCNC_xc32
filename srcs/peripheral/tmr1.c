#include "tmr1.h"
#include "pins.h"

volatile static TMR1_TIMER_OBJECT tmr1Obj;

void TMR1_Initialize(void)
{
    /* Disable Timer */
    T1CONCLR = _T1CON_ON_MASK;

    /*
    SIDL = 0
    TWDIS = 0
    TGATE = 0
    TCKPS = 2
    TSYNC = 0
    TCS = 0
    */
    T1CONSET = 0x20;

    /* Clear counter */
    TMR1 = 0x0;

    /*Set period */
    PR1 = 31248;

    /* Setup TMR1 Interrupt */
    TMR1_InterruptEnable();  /* Enable interrupt on the way out */
}


void TMR1_Start (void)
{
    T1CONSET = _T1CON_ON_MASK;
}


void TMR1_Stop (void)
{
    T1CONCLR = _T1CON_ON_MASK;
}


void TMR1_PeriodSet(uint16_t period)
{
    PR1 = period;
}


uint16_t TMR1_PeriodGet(void)
{
    return (uint16_t)PR1;
}


uint16_t TMR1_CounterGet(void)
{
    return((uint16_t)TMR1);
}

uint32_t TMR1_FrequencyGet(void)
{
    return (781250);
}

void __attribute__((used)) TIMER1_InterruptHandler (void)
{
    uint32_t status = IFS0bits.T1IF;
    IFS0CLR = _IFS0_T1IF_MASK;

    LED3 = !LED3;

    if((tmr1Obj.callback_fn != NULL))
    {
        uintptr_t context = tmr1Obj.context;
        tmr1Obj.callback_fn(status, context);
    }
}


void TMR1_InterruptEnable(void)
{
    IEC0SET = _IEC0_T1IE_MASK;
}


void TMR1_InterruptDisable(void)
{
    IEC0CLR = _IEC0_T1IE_MASK;
}


void TMR1_CallbackRegister( TMR1_CALLBACK callback_fn, uintptr_t context )
{
    /* - Save callback_fn and context in local memory */
    tmr1Obj.callback_fn = callback_fn;
    tmr1Obj.context = context;
}