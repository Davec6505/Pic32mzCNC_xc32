#include "kinematics.h"

#include <math.h>

#define AVR446_INITIAL_DELAY_FACTOR 0.676
#define DDS_SMOOTHSTEP_LUT_SIZE 256U

static const uint16_t dds_smoothstep_lut[DDS_SMOOTHSTEP_LUT_SIZE] = {
    0, 3, 12, 27, 48, 75, 107, 145, 189, 239, 294, 355, 422, 494, 571, 654,
    742, 835, 934, 1037, 1146, 1260, 1379, 1503, 1632, 1766, 1905, 2049, 2197, 2350, 2508, 2670,
    2837, 3009, 3185, 3365, 3550, 3739, 3932, 4130, 4332, 4538, 4748, 4962, 5180, 5402, 5628, 5858,
    6092, 6330, 6571, 6816, 7064, 7316, 7572, 7831, 8094, 8360, 8629, 8901, 9177, 9456, 9739, 10024,
    10312, 10604, 10898, 11195, 11495, 11798, 12104, 12412, 12724, 13037, 13354, 13673, 13994, 14318, 14644, 14973,
    15303, 15637, 15972, 16309, 16649, 16991, 17334, 17680, 18027, 18377, 18728, 19081, 19436, 19792, 20150, 20510,
    20871, 21234, 21598, 21964, 22331, 22699, 23068, 23439, 23811, 24184, 24558, 24933, 25309, 25686, 26064, 26442,
    26822, 27202, 27583, 27964, 28346, 28729, 29112, 29496, 29880, 30264, 30649, 31033, 31419, 31804, 32189, 32575,
    32960, 33346, 33731, 34116, 34502, 34886, 35271, 35655, 36039, 36423, 36806, 37189, 37571, 37952, 38333, 38713,
    39093, 39471, 39849, 40226, 40602, 40977, 41351, 41724, 42096, 42467, 42836, 43204, 43571, 43937, 44301, 44664,
    45025, 45385, 45743, 46099, 46454, 46807, 47158, 47508, 47855, 48201, 48544, 48886, 49226, 49563, 49898, 50232,
    50562, 50891, 51217, 51541, 51862, 52181, 52498, 52811, 53123, 53431, 53737, 54040, 54340, 54637, 54931, 55223,
    55511, 55796, 56079, 56358, 56634, 56906, 57175, 57441, 57704, 57963, 58219, 58471, 58719, 58964, 59205, 59443,
    59677, 59907, 60133, 60355, 60573, 60787, 60997, 61203, 61405, 61603, 61796, 61985, 62170, 62350, 62526, 62698,
    62865, 63027, 63185, 63338, 63486, 63630, 63769, 63903, 64032, 64156, 64275, 64389, 64498, 64601, 64700, 64793,
    64881, 64964, 65041, 65113, 65180, 65241, 65296, 65346, 65390, 65428, 65460, 65487, 65508, 65523, 65532, 65535
};

uint32_t dds_at_step(uint32_t start_dds, uint32_t end_dds,
                     uint32_t completed_steps, uint32_t ramp_steps)
{
    if (ramp_steps == 0U || completed_steps >= ramp_steps)
        return end_dds;

    uint32_t index = (uint32_t)(((uint64_t)completed_steps *
        (DDS_SMOOTHSTEP_LUT_SIZE - 1U)) / ramp_steps);
    int64_t delta = (int64_t)end_dds - (int64_t)start_dds;
    int64_t adjustment = ((int64_t)dds_smoothstep_lut[index] * delta) / 65536LL;
    return (uint32_t)((int64_t)start_dds + adjustment);
}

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