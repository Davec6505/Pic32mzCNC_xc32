#ifndef INITIALIZE_H
#define INITIALIZE_H

/**
 * @author David Coetzee
 * @date 2024-06-18
 * @version 1.0
 * @details This header file contains the declaration of the system configuration function and relevant macros for initializing the system clock and peripheral settings.
 * @brief Provides system initialization functions and configuration macros
 * @file initialize.h
 * @brief System initialization header file
 */

 #include "uart2.h"
 #include "plib_coretimer.h"
 #include "pins.h"

#define SYS_CLK_FREQ 200000000UL   // System clock frequency (Hz) - 200MHz


/** Configure clocks, pins, and peripherals for the controller. */
void Config(void);

#endif // INITIALIZE_H