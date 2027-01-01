#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "../incs/globals.h"

/* Mock PIC32 registers and masks used by the Timer2/3 driver. */
#define _T2CON_ON_MASK  0x00008000U
#define _IFS0_T3IF_MASK 0x00004000U
#define _IEC0_T3IE_MASK 0x00004000U

uint32_t T2CON, T3CON, T2CONSET, T2CONCLR;
uint32_t TMR2, TMR3, PR2, PR3;
uint32_t IEC0, IEC0SET, IEC0CLR, IFS0CLR;

struct {
    unsigned T3IP;
    unsigned T3IS;
} IPC3bits;

struct {
    unsigned T3IF;
} IFS0bits;

#include "..\srcs\peripheral\tmrs\tmr23.c"

int main(void)
{
    /* Stopping must request both timer stop and pending-flag clear. */
    T2CONCLR = 0U;
    IFS0CLR = 0U;
    IEC0 = _IEC0_T3IE_MASK;

    TMR23_Stop();

    assert(T2CONCLR == _T2CON_ON_MASK);
    assert(IFS0CLR == _IFS0_T3IF_MASK);
    assert(IEC0CLR == _IEC0_T3IE_MASK);
    assert(IEC0SET == _IEC0_T3IE_MASK);

    IEC0 = 0U;
    IEC0SET = 0U;
    TMR23_Stop();
    assert(IEC0SET == 0U);

    /* A stopped timer accepts its initial period regardless of the count. */
    T2CON = 0U;
    TMR2 = 100U;
    assert(TMR23_PeriodSet(50U));
    assert(PR2 == 50U);

    /* A running timer must not miss the new compare or have a pending match. */
    T2CON = _T2CON_ON_MASK;
    IFS0bits.T3IF = 0U;
    TMR2 = 49U;
    assert(TMR23_PeriodSet(50U));
    TMR2 = 50U;
    assert(!TMR23_PeriodSet(50U));
    TMR2 = 10U;
    IFS0bits.T3IF = 1U;
    assert(!TMR23_PeriodSet(50U));

    puts("Timer2/3 test passed");
    return 0;
}