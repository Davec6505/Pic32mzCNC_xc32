#include "ocr.h"
#include <xc.h>
#include <stdint.h>

#define OCR_MASTER_RISE_TICKS 200U
#define OCR_MASTER_FALL_TICKS 40U
#define OCR_MASTER_GUARD_TICKS 8U

typedef struct {
    volatile uint32_t* timer_set;
    volatile uint32_t* timer_clear;
    volatile uint32_t* timer_count;
    volatile uint32_t* timer_period;
    volatile uint32_t* control;
    volatile uint32_t* compare;
    volatile uint32_t* compare_secondary;
    volatile uint32_t* interrupt_enable;
    volatile uint32_t* interrupt_disable;
    volatile uint32_t* interrupt_clear;
    volatile uint32_t* interrupt_flags;
    uint32_t timer_on_mask;
    uint32_t control_on_mask;
    uint32_t control_mode;
    uint32_t continuous_mode;
    uint32_t interrupt_enable_mask;
    uint32_t interrupt_flag_mask;
} ocr_channel_t;

static const ocr_channel_t ocr_channels[AXIS_COUNT] = {
    { &T2CONSET, &T2CONCLR, &TMR2, &PR2, &OC5CON, &OC5R, &OC5RS,
      &IEC0SET, &IEC0CLR, &IFS0CLR, &IFS0, _T2CON_ON_MASK, _OC5CON_ON_MASK,
      _OC5CON_OCM2_MASK, _OC5CON_OCM2_MASK | _OC5CON_OCM0_MASK,
      _IEC0_OC5IE_MASK, _IFS0_OC5IF_MASK },
    { &T4CONSET, &T4CONCLR, &TMR4, &PR4, &OC2CON, &OC2R, &OC2RS,
      &IEC0SET, &IEC0CLR, &IFS0CLR, &IFS0, _T4CON_ON_MASK, _OC2CON_ON_MASK,
      _OC2CON_OCM2_MASK, _OC2CON_OCM2_MASK | _OC2CON_OCM0_MASK,
      _IEC0_OC2IE_MASK, _IFS0_OC2IF_MASK },
    { &T6CONSET, &T6CONCLR, &TMR6, &PR6, &OC7CON, &OC7R, &OC7RS,
      &IEC1SET, &IEC1CLR, &IFS1CLR, &IFS1, _T6CON_ON_MASK, _OC7CON_ON_MASK,
      _OC7CON_OCM2_MASK, _OC7CON_OCM2_MASK | _OC7CON_OCM0_MASK,
      _IEC1_OC7IE_MASK, _IFS1_OC7IF_MASK },
    { &T5CONSET, &T5CONCLR, &TMR5, &PR5, &OC3CON, &OC3R, &OC3RS,
      &IEC0SET, &IEC0CLR, &IFS0CLR, &IFS0, _T5CON_ON_MASK, _OC3CON_ON_MASK,
      _OC3CON_OCM2_MASK | _OC3CON_OCTSEL_MASK,
      _OC3CON_OCM2_MASK | _OC3CON_OCM0_MASK | _OC3CON_OCTSEL_MASK,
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
    *channel->control = 0U;
    *channel->control = channel->control_mode;
    *channel->timer_count = 0U;
    *channel->timer_period = UINT16_MAX;
    *channel->compare = (uint32_t)period_ticks - pulse_ticks;
    *channel->compare_secondary = period_ticks;
    *channel->interrupt_clear = channel->interrupt_flag_mask;
    *channel->control = channel->control_mode | channel->control_on_mask;
    *channel->timer_set = channel->timer_on_mask;
    return true;
}

static bool ocr_master_timing(uint16_t min_period_ticks, uint16_t pulse_ticks,
                              uint32_t* rise, uint32_t* fall)
{
    if (pulse_ticks == 0U ||
        min_period_ticks <= (uint32_t)pulse_ticks + OCR_MASTER_GUARD_TICKS * 3U ||
        rise == NULL || fall == NULL)
        return false;

    // The high pulse crosses rollover; its low interval provides the ISR window.
    *rise = min(OCR_MASTER_RISE_TICKS,
                (uint32_t)min_period_ticks - pulse_ticks - 1U);
    *fall = min(OCR_MASTER_FALL_TICKS, *rise / 4U);
    return *rise > *fall + OCR_MASTER_GUARD_TICKS * 2U;
}

bool OCR_MasterTimingSupported(uint16_t min_period_ticks, uint16_t pulse_ticks)
{
    uint32_t rise, fall;
    return ocr_master_timing(min_period_ticks, pulse_ticks, &rise, &fall);
}

bool OCR_StartMaster(E_AXIS axis, uint16_t period_ticks, uint16_t min_period_ticks,
                     uint16_t pulse_ticks)
{
    uint32_t rise, fall;
    if ((unsigned int)axis >= AXIS_COUNT || period_ticks < min_period_ticks ||
        !ocr_master_timing(min_period_ticks, pulse_ticks, &rise, &fall))
        return false;

    const ocr_channel_t* channel = &ocr_channels[axis];
    *channel->timer_clear = channel->timer_on_mask;
    *channel->control = 0U;
    *channel->control = channel->continuous_mode;
    *channel->timer_count = 0U;
    *channel->timer_period = (uint32_t)period_ticks - 1U;
    *channel->compare = rise;
    *channel->compare_secondary = fall;
    *channel->interrupt_clear = channel->interrupt_flag_mask;
    *channel->control = channel->continuous_mode | channel->control_on_mask;
    *channel->timer_set = channel->timer_on_mask;
    return true;
}

bool OCR_UpdateMaster(E_AXIS axis, uint16_t period_ticks)
{
    if ((unsigned int)axis >= AXIS_COUNT)
        return false;
    const ocr_channel_t* channel = &ocr_channels[axis];
    uint32_t interrupt_state = __builtin_disable_interrupts();
    uint32_t count = *channel->timer_count;
    uint32_t rise = *channel->compare;
    uint32_t fall = *channel->compare_secondary;
    bool valid = count >= fall && count + OCR_MASTER_GUARD_TICKS < rise &&
                 period_ticks > rise;
    if (valid) {
        *channel->timer_period = (uint32_t)period_ticks - 1U;
        count = *channel->timer_count;
        valid = count >= fall && count < rise;
    }
    __builtin_mtc0(12, 0, interrupt_state);
    return valid;
}

bool OCR_ArmFollower(E_AXIS master, E_AXIS follower, uint16_t pulse_ticks)
{
    if ((unsigned int)master >= AXIS_COUNT || (unsigned int)follower >= AXIS_COUNT ||
        master == follower || pulse_ticks == 0U)
        return false;
        
    const ocr_channel_t* master_channel = &ocr_channels[master];
    const ocr_channel_t* follower_channel = &ocr_channels[follower];
    uint32_t count = *master_channel->timer_count;
    uint32_t rise = *master_channel->compare;
    if (count + OCR_MASTER_GUARD_TICKS >= rise)
        return false;

    uint32_t delay = rise - count - OCR_MASTER_GUARD_TICKS + pulse_ticks;
    if (delay > UINT16_MAX || !OCR_ArmPulse(follower, (uint16_t)delay, pulse_ticks))
        return false;

    uint32_t master_now = *master_channel->timer_count;
    uint32_t follower_now = *follower_channel->timer_count;
    uint32_t master_fall = *master_channel->timer_period + 1U - master_now +
                           *master_channel->compare_secondary;
    return master_now >= count && master_now < rise && follower_now < delay &&
           delay - follower_now + OCR_MASTER_GUARD_TICKS < master_fall;
}

bool OCR_FollowerComplete(E_AXIS axis)
{
    if ((unsigned int)axis >= AXIS_COUNT)
        return false;
    const ocr_channel_t* channel = &ocr_channels[axis];
    return (*channel->interrupt_flags & channel->interrupt_flag_mask) != 0U;
}

bool OCR_StopMasterAfterPulse(E_AXIS axis)
{
    if ((unsigned int)axis >= AXIS_COUNT)
        return false;
    const ocr_channel_t* channel = &ocr_channels[axis];
    *channel->timer_clear = channel->timer_on_mask;
    uint32_t count = *channel->timer_count;
    bool valid = count >= *channel->compare_secondary && count < *channel->compare;
    (void)OCR_StopAxis(axis);
    return valid;
}

bool OCR_StopAxis(E_AXIS axis)
{
    if ((unsigned int)axis >= AXIS_COUNT)
        return false;

    const ocr_channel_t* channel = &ocr_channels[axis];
    *channel->interrupt_disable = channel->interrupt_enable_mask;
    *channel->timer_clear = channel->timer_on_mask;
    *channel->control = 0U;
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
