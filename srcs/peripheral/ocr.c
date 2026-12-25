#include "ocr.h"
#include <xc.h>
#include <stdint.h>

typedef struct {
    volatile uint32_t* timer_set;
    volatile uint32_t* timer_clear;
    volatile uint32_t* timer_count;
    volatile uint32_t* control;
    volatile uint32_t* compare;
    volatile uint32_t* compare_secondary;
    volatile uint32_t* interrupt_enable;
    volatile uint32_t* interrupt_disable;
    volatile uint32_t* interrupt_clear;
    uint32_t timer_on_mask;
    uint32_t control_on_mask;
    uint32_t control_mode;
    uint32_t interrupt_enable_mask;
    uint32_t interrupt_flag_mask;
} ocr_channel_t;

static const ocr_channel_t ocr_channels[AXIS_COUNT] = {
    { &T2CONSET, &T2CONCLR, &TMR2, &OC5CON, &OC5R, &OC5RS,
      &IEC0SET, &IEC0CLR, &IFS0CLR, _T2CON_ON_MASK, _OC5CON_ON_MASK, _OC5CON_OCM2_MASK,
      _IEC0_OC5IE_MASK, _IFS0_OC5IF_MASK },
    { &T4CONSET, &T4CONCLR, &TMR4, &OC2CON, &OC2R, &OC2RS,
      &IEC0SET, &IEC0CLR, &IFS0CLR, _T4CON_ON_MASK, _OC2CON_ON_MASK, _OC2CON_OCM2_MASK,
      _IEC0_OC2IE_MASK, _IFS0_OC2IF_MASK },
    { &T6CONSET, &T6CONCLR, &TMR6, &OC7CON, &OC7R, &OC7RS,
      &IEC1SET, &IEC1CLR, &IFS1CLR, _T6CON_ON_MASK, _OC7CON_ON_MASK, _OC7CON_OCM2_MASK,
      _IEC1_OC7IE_MASK, _IFS1_OC7IF_MASK },
    { &T5CONSET, &T5CONCLR, &TMR5, &OC3CON, &OC3R, &OC3RS,
      &IEC0SET, &IEC0CLR, &IFS0CLR, _T5CON_ON_MASK, _OC3CON_ON_MASK,
      _OC3CON_OCM2_MASK | _OC3CON_OCTSEL_MASK,
      _IEC0_OC3IE_MASK, _IFS0_OC3IF_MASK }
};

void OCR_Initialize(void)
{
    IEC0CLR = _IEC0_OC2IE_MASK | _IEC0_OC3IE_MASK |
              _IEC0_OC5IE_MASK | _IEC0_OC6IE_MASK;
    IEC1CLR = _IEC1_OC7IE_MASK | _IEC1_OC8IE_MASK;
    IFS0CLR = _IFS0_OC2IF_MASK | _IFS0_OC3IF_MASK |
              _IFS0_OC5IF_MASK | _IFS0_OC6IF_MASK;
    IFS1CLR = _IFS1_OC7IF_MASK | _IFS1_OC8IF_MASK;

    IPC6bits.OC5IP = 3;
    IPC6bits.OC5IS = 0;
    IPC3bits.OC2IP = 3;
    IPC3bits.OC2IS = 0;
    IPC8bits.OC7IP = 3;
    IPC8bits.OC7IS = 0;
    IPC4bits.OC3IP = 3;
    IPC4bits.OC3IS = 0;

    OC2CON = 0;
    OC3CON = 0;
    OC5CON = 0;
    OC6CON = 0;
    OC7CON = 0;
    OC8CON = 0;

    T2CON = _T2CON_TCKPS1_MASK | _T2CON_TCKPS2_MASK;
    T3CON = _T3CON_TCKPS1_MASK | _T3CON_TCKPS2_MASK;
    T4CON = _T4CON_TCKPS1_MASK | _T4CON_TCKPS2_MASK;
    T5CON = _T5CON_TCKPS1_MASK | _T5CON_TCKPS2_MASK;
    T6CON = _T6CON_TCKPS1_MASK | _T6CON_TCKPS2_MASK;
    T7CON = _T7CON_TCKPS1_MASK | _T7CON_TCKPS2_MASK;

    TMR2 = 0;
    TMR3 = 0;
    TMR4 = 0;
    TMR5 = 0;
    TMR6 = 0;
    TMR7 = 0;
    PR2 = UINT16_MAX;
    PR3 = UINT16_MAX;
    PR4 = UINT16_MAX;
    PR5 = UINT16_MAX;
    PR6 = UINT16_MAX;
    PR7 = UINT16_MAX;

    OC5CON = _OC5CON_OCM2_MASK;
    OC2CON = _OC2CON_OCM2_MASK;
    OC7CON = _OC7CON_OCM2_MASK;
    OC3CON = _OC3CON_OCM2_MASK | _OC3CON_OCTSEL_MASK;
    OC6CON = _OC6CON_OCM2_MASK | _OC6CON_OCTSEL_MASK;
    OC8CON = _OC8CON_OCM2_MASK | _OC8CON_OCTSEL_MASK;
}

bool OCR_ArmPulse(E_AXIS axis, uint16_t period_ticks, uint16_t pulse_ticks)
{
    if ((unsigned int)axis >= AXIS_COUNT || pulse_ticks == 0U ||
        period_ticks <= pulse_ticks)
        return false;

    const ocr_channel_t* channel = &ocr_channels[axis];
    *channel->timer_clear = channel->timer_on_mask;
    *channel->control = channel->control_mode;
    *channel->timer_count = 0U;
    *channel->compare = (uint32_t)period_ticks - pulse_ticks;
    *channel->compare_secondary = period_ticks;
    *channel->interrupt_clear = channel->interrupt_flag_mask;
    *channel->control = channel->control_mode | channel->control_on_mask;
    *channel->timer_set = channel->timer_on_mask;
    return true;
}

bool OCR_StopAxis(E_AXIS axis)
{
    if ((unsigned int)axis >= AXIS_COUNT)
        return false;

    const ocr_channel_t* channel = &ocr_channels[axis];
    *channel->interrupt_disable = channel->interrupt_enable_mask;
    *channel->timer_clear = channel->timer_on_mask;
    *channel->control = channel->control_mode;
    *channel->interrupt_clear = channel->interrupt_flag_mask;
    return true;
}

bool OCR_ClearInterrupt(E_AXIS axis)
{
    if ((unsigned int)axis >= AXIS_COUNT)
        return false;
    const ocr_channel_t* channel = &ocr_channels[axis];
    *channel->interrupt_clear = channel->interrupt_flag_mask;
    return true;
}

bool OCR_EnableInterrupt(E_AXIS axis)
{
    if ((unsigned int)axis >= AXIS_COUNT)
        return false;
    const ocr_channel_t* channel = &ocr_channels[axis];
    *channel->interrupt_enable = channel->interrupt_enable_mask;
    return true;
}
