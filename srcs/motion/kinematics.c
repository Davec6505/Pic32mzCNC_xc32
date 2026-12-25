#include "kinematics.h"

#include <math.h>

#define AVR446_INITIAL_DELAY_FACTOR 0.676

bool KINEMATICS_CalculateInitialDelay(uint32_t timer_frequency,
                                      double acceleration,
                                      uint16_t* initial_delay)
{
    if (initial_delay == NULL || timer_frequency == 0U ||
        !isfinite(acceleration) || acceleration <= 0.0)
        return false;

    double delay = AVR446_INITIAL_DELAY_FACTOR * (double)timer_frequency *
                   sqrt(2.0 / acceleration);
    if (!isfinite(delay) || delay <= 0.0 || delay > (double)UINT16_MAX)
        return false;

    *initial_delay = (uint16_t)ceil(delay);
    return true;
}