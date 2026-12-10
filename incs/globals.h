#ifndef GLOBALS_H
#define GLOBALS_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>


/**
 * @file globals.h
 * @brief Global definitions and macros for the system.
 */
#define AXIS_COUNT 3

/**
 * @brief Core frequency of the system
 */
#define CORE_FREQ 200000000UL


/**
 * @brief Peripheral Bus Clock divider values
 */
#define PBCLK_1DIV 0UL // Peripheral Bus Clock divider x 1
#define PBCLK_2DIV 1UL // Peripheral Bus Clock divider x 2
#define PBCLK_3DIV 2UL // Peripheral Bus Clock divider x 3
#define PBCLK_4DIV 3UL // Peripheral Bus Clock divider x 4
#define PBCLK_5DIV 4UL // Peripheral Bus Clock divider x 5
#define PBCLK_6DIV 5UL // Peripheral Bus Clock divider x 6
#define PBCLK_7DIV 6UL // Peripheral Bus Clock divider x 7

/**
 * @brief Peripheral Bus Clock 3 frequency
 */
#define PBCLK3_FREQ (CORE_FREQ / (PBCLK_4DIV + 1UL)) //200mhz / 4 = 50mhz


/**
 *  @brief Delay macros
 */
#define delay_ms(ms)  CORETIMER_DelayMs(ms)

/**
 *@brief Bit field and masking macros
 */
#define bit(n)              (1 << n)
#define bit_true(x,mask)    (x |= mask)
#define bit_false(x,mask)   (x &= ~mask)
#define bit_toggle(x,mask)  (x ^= mask)
#define bit_istrue(x,mask)  ((x & mask) != 0)
#define bit_isfalse(x,mask) ((x & mask) == 0)


/**
 *@brief Max and min macros
 */
#define max(a,b) (((a) > (b)) ? (a) : (b))
#define min(a,b) (((a) < (b)) ? (a) : (b))


/**
 * Global clock structure
 */
typedef struct{
    volatile uint32_t millis;
    volatile uint8_t m_flags;
} clk;
extern clk global_clk;



/** 
 * Macro to update a clock counter and toggle a flag when a certain number of ticks is reached
 */
#define UPDATE_CLOCK(counter, ticks, flag) \
    ((counter)++,                          \
     ((counter) >= (ticks))                \
         ? ((counter) = 0, (flag) = !(flag)) \
         : (void)0)

#define TOGGLE(pin, flag, clk) \
    ((clk)                         \
        ? ((flag) ? (void)0 : ((pin) = 1, (flag) = 1)) \
        : ((flag) ? ((pin) = 0, (flag) = 0) : (void)0))
    

#if !defined(CORE_FREQ)
#error "CORE_FREQ must be defined"
#endif




#endif // GLOBALS_H