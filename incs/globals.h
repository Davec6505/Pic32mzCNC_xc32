#ifndef GLOBALS_H
#define GLOBALS_H

#include <xc.h>

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <stdarg.h>
#include <string.h>

#include <errno.h>




/**
 * @file globals.h
 * @brief Global definitions and macros for the system.
 */
#define WCS_COUNT 6
#define AXIS_COUNT 4

/** 
 * @brief Define whether the A axis is rotary or linear
 */
#define A_AXIS_ROTARY  0  // 0 = linear, 1 = rotary

typedef enum {
    AXIS_X = 0,
    AXIS_Y,
    AXIS_Z,
    AXIS_A,
    NUM_AXIS = AXIS_COUNT
} E_AXIS;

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
 * @brief $G for ugs reporting
 */
typedef struct {
    uint16_t motion;          // G-code × 10: G0=0, G1=10, G38.2=382
    uint8_t wcs;              // 0=G54 through 5=G59
    uint8_t plane;            // 17, 18 or 19
    uint8_t units;            // 20=inches, 21=mm
    uint8_t distance;         // 90=absolute, 91=incremental
    uint8_t feed_mode;        // 93=inverse time, 94=units/min
    uint8_t spindle;          // 3=CW, 4=CCW, 5=off
    bool coolant_mist;
    bool coolant_flood;
    uint8_t tool;
    float feed_rate;
    float spindle_speed;
} GCODE_ParserState;

/**
 * @brief Runtime state of the CNC machine
 */
typedef struct {
    int32_t position_steps[AXIS_COUNT];
    bool position_referenced;
} CNC_RuntimeState;
extern CNC_RuntimeState cnc_runtime;

/** 
 * Macro to update a clock counter and toggle a flag when a certain number of ticks is reached
 */
   

#if !defined(CORE_FREQ)
#error "CORE_FREQ must be defined"
#endif




#endif // GLOBALS_H