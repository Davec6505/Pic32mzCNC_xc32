#include "tmr1.h"
#include "pins.h"

static volatile TMR1_TIMER_OBJECT tmr1Obj;

void TMR1_Initialize(void)
{
    /* Disable Timer */
    //T1CONCLR = _T1CON_ON_MASK;
    T1CON = 0;

        /* Clear counter */
    TMR1 = 0;

    /*
    SIDL = 0
    TWDIS = 0
    TGATE = 0
    TCKPS = 0 = 1/1
    TSYNC = 0
    TCS = 0
    */
    T1CONCLR =  _T1CON_TCKPS0_MASK | _T1CON_TCKPS1_MASK ; // 1/1 prescaler

    /*Set period */

    PR1 = TMR1_PR1;

    /* Setup TMR1 priority 5 sub-priority 0 Interrupt */
    IPC1bits.T1IP = 5;  /* Set Timer1 interrupt priority 5 */
    IPC1bits.T1IS = 0;  /* Set Timer1 interrupt subpriority 0 */

    IEC0SET = _IEC0_T1IE_MASK;  /* Enable Timer1 interrupt */
    IFS0CLR = _IFS0_T1IF_MASK;  /* Clear any existing interrupt flag */
    //TMR1_InterruptEnable();  /* Enable interrupt on the way out */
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
    return PBCLK3_FREQ / T1_USE_PRE_SCALER_1;
}

double TMR1_UpdateFrequencyGet(void)
{
    return (double)TMR1_FrequencyGet() /
           ((double)TMR1_PeriodGet() + 1.0);
}

void __attribute__((used)) TMR1_InterruptHandler (void)
{
    uint32_t status = IFS0bits.T1IF;
    IFS0CLR = _IFS0_T1IF_MASK;

    LED4_Toggle();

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