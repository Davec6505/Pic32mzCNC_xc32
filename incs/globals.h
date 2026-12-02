#ifndef GLOBALS_H
#define GLOBALS_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>
#include "initialize.h"


#define delay_ms(ms)  CORETIMER_DelayMs(ms)

typedef struct{
    uint32_t millis;
    uint8_t m10: 1;
    uint8_t m100: 1;
    uint8_t m250: 1;
    uint8_t m500: 1;
    uint8_t m1000: 1;
    uint8_t m2000: 1;
    uint8_t m2500: 1;
} clk;
extern clk global_clk;

#define UPDATE_CLOCK(counter, ticks, flag) \
        (counter)++; \
        if (counter >= ticks)                \
        {                                    \
            (counter) = 0;               \
            (flag) = ! (flag);           \
        }                                     \

#define TOGGLE(pin, flag,clk)    \
        if(clk && !flag) { \
            pin = 1; \
            flag = 1; \
        } \
        if(!clk && flag) { \
            pin = 0; \
            flag = 0; \
        }
    
#endif // GLOBALS_H