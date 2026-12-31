#include "tmr4_mock.h"
#include "tmr4.h"

static uint32_t timer_frequency = 6250000U;

void TMR4_MockSetFrequency(uint32_t frequency)
{
    timer_frequency = frequency;
}

uint32_t TMR4_FrequencyGet(void)
{
    return timer_frequency;
}
