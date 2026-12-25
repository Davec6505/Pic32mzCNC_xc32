#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "ocr.h"
#include <xc.h>

uint32_t IEC0SET, IEC1SET, IEC0CLR, IEC1CLR, IFS0, IFS1, IFS0CLR, IFS1CLR;
test_ipc3 IPC3bits;
test_ipc4 IPC4bits;
test_ipc6 IPC6bits;
test_ipc8 IPC8bits;
uint32_t OC2CON, OC3CON, OC5CON, OC6CON, OC7CON, OC8CON;
uint32_t T2CON, T3CON, T4CON, T5CON, T6CON, T7CON;
uint32_t TMR2, TMR3, TMR4, TMR5, TMR6, TMR7;
uint32_t PR2, PR3, PR4, PR5, PR6, PR7;
uint32_t T2CONSET, T2CONCLR, T4CONSET, T4CONCLR;
uint32_t T5CONSET, T5CONCLR, T6CONSET, T6CONCLR;
uint32_t OC2R, OC2RS, OC3R, OC3RS, OC5R, OC5RS, OC7R, OC7RS;

int main(void)
{
    OC2CON = OC3CON = OC5CON = OC6CON = OC7CON = OC8CON = UINT32_MAX;
    T2CON = T3CON = T4CON = T5CON = T6CON = T7CON = UINT32_MAX;
    TMR2 = TMR3 = TMR4 = TMR5 = TMR6 = TMR7 = UINT32_MAX;

    OCR_Initialize();

    assert(OC5CON == _OC5CON_OCM2_MASK);
    assert(OC2CON == _OC2CON_OCM2_MASK);
    assert(OC7CON == _OC7CON_OCM2_MASK);
    assert(OC3CON == (_OC3CON_OCM2_MASK | _OC3CON_OCTSEL_MASK));
    assert(OC6CON == (_OC6CON_OCM2_MASK | _OC6CON_OCTSEL_MASK));
    assert(OC8CON == (_OC8CON_OCM2_MASK | _OC8CON_OCTSEL_MASK));
    assert(T2CON == (_T2CON_TCKPS1_MASK | _T2CON_TCKPS2_MASK));
    assert(T3CON == T2CON && T4CON == T2CON && T5CON == T2CON &&
           T6CON == T2CON && T7CON == T2CON);
    assert(TMR2 == 0 && TMR3 == 0 && TMR4 == 0 &&
           TMR5 == 0 && TMR6 == 0 && TMR7 == 0);
    assert(PR2 == UINT16_MAX && PR3 == UINT16_MAX && PR4 == UINT16_MAX &&
           PR5 == UINT16_MAX && PR6 == UINT16_MAX && PR7 == UINT16_MAX);
    assert(IEC0CLR == (_IEC0_OC2IE_MASK | _IEC0_OC3IE_MASK |
                       _IEC0_OC5IE_MASK | _IEC0_OC6IE_MASK));
    assert(IEC1CLR == (_IEC1_OC7IE_MASK | _IEC1_OC8IE_MASK));
    assert(IFS0CLR == IEC0CLR && IFS1CLR == IEC1CLR);
    assert(IPC3bits.OC2IP == 3U && IPC4bits.OC3IP == 3U);
    assert(IPC6bits.OC5IP == 3U && IPC8bits.OC7IP == 3U);

    assert(!OCR_ArmPulse(AXIS_X, 10U, 10U));
    assert(!OCR_ArmPulse(AXIS_X, 10U, 0U));
    assert(!OCR_ArmPulse(NUM_AXIS, 10U, 1U));
    assert(!OCR_ArmPulse((E_AXIS)-1, 10U, 1U));
    assert(T2CONSET == 0U);

    assert(OCR_ArmPulse(AXIS_X, 800U, 8U));
    assert(OC5R == 792U && OC5RS == 800U);
    assert(OC5CON == (_OC5CON_OCM2_MASK | _OC5CON_ON_MASK));
    assert(TMR2 == 0U && T2CONSET == _T2CON_ON_MASK);
    assert(T2CONCLR == _T2CON_ON_MASK && IFS0CLR == _IFS0_OC5IF_MASK);
    assert(OCR_EnableInterrupt(AXIS_X));
    assert(IEC0SET == _IEC0_OC5IE_MASK);
    assert(OCR_ClearInterrupt(AXIS_X));
    assert(IFS0CLR == _IFS0_OC5IF_MASK);

    assert(OCR_ArmPulse(AXIS_Y, 600U, 8U));
    assert(OC2R == 592U && OC2RS == 600U && T4CONSET == _T4CON_ON_MASK);
    assert(OCR_ArmPulse(AXIS_Z, 400U, 8U));
    assert(OC7R == 392U && OC7RS == 400U && T6CONSET == _T6CON_ON_MASK);
    assert(OCR_ArmPulse(AXIS_A, 200U, 8U));
    assert(OC3R == 192U && OC3RS == 200U && T5CONSET == _T5CON_ON_MASK);
    assert(OC3CON == (_OC3CON_OCM2_MASK | _OC3CON_OCTSEL_MASK | _OC3CON_ON_MASK));

    assert(OCR_StopAxis(AXIS_A));
    assert(IEC0CLR == _IEC0_OC3IE_MASK && IFS0CLR == _IFS0_OC3IF_MASK);
    assert(T5CONCLR == _T5CON_ON_MASK);
    assert(OC3CON == (_OC3CON_OCM2_MASK | _OC3CON_OCTSEL_MASK));
    assert(OCR_StopAxis(AXIS_X));
    assert(IEC0CLR == _IEC0_OC5IE_MASK && IFS0CLR == _IFS0_OC5IF_MASK);
    assert(T2CONCLR == _T2CON_ON_MASK && OC5CON == _OC5CON_OCM2_MASK);
    assert(OCR_StopAxis(AXIS_Y));
    assert(IEC0CLR == _IEC0_OC2IE_MASK && IFS0CLR == _IFS0_OC2IF_MASK);
    assert(T4CONCLR == _T4CON_ON_MASK && OC2CON == _OC2CON_OCM2_MASK);
    assert(OCR_StopAxis(AXIS_Z));
    assert(IEC1CLR == _IEC1_OC7IE_MASK && IFS1CLR == _IFS1_OC7IF_MASK);
    assert(T6CONCLR == _T6CON_ON_MASK && OC7CON == _OC7CON_OCM2_MASK);
    assert(!OCR_StopAxis(NUM_AXIS));
    assert(!OCR_EnableInterrupt(NUM_AXIS));
    assert(!OCR_ClearInterrupt(NUM_AXIS));
    puts("OCR initialization tests passed");
    return 0;
}
