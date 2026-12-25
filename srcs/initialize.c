#include <xc.h>
#include <sys/attribs.h>
#include "globals.h"
#include "pins.h"
#include "uart2.h"
#include "peripheral/plib_coretimer.h"
#include "peripheral/tmr1.h"
#include "peripheral/ocr.h"

/*** DEVCFG0 ***/
#pragma config DEBUG =      OFF
#pragma config JTAGEN =     OFF
#pragma config ICESEL =     ICS_PGx1
#pragma config TRCEN =      OFF
#pragma config BOOTISA =    MIPS32
#pragma config FECCCON =    OFF_UNLOCKED
#pragma config FSLEEP =     OFF
#pragma config DBGPER =     PG_ALL
#pragma config SMCLR =      MCLR_NORM
#pragma config SOSCGAIN =   GAIN_LEVEL_3
#pragma config SOSCBOOST =  ON
#pragma config POSCGAIN =   GAIN_LEVEL_3
#pragma config POSCBOOST =  ON
#pragma config EJTAGBEN =   NORMAL
#pragma config CP =         OFF

/*** DEVCFG1 ***/
#pragma config FNOSC =      SPLL
#pragma config DMTINTV =    WIN_127_128
#pragma config FSOSCEN =    OFF
#pragma config IESO =       OFF
#pragma config POSCMOD =    EC
#pragma config OSCIOFNC =   OFF
#pragma config FCKSM =      CSECME
#pragma config WDTPS =      PS1048576
#pragma config WDTSPGM =    STOP
#pragma config FWDTEN =     OFF
#pragma config WINDIS =     NORMAL
#pragma config FWDTWINSZ =  WINSZ_25
#pragma config DMTCNT =     DMT31
#pragma config FDMTEN =     OFF

/*** DEVCFG2 ***/
#pragma config FPLLIDIV =   DIV_3
#pragma config FPLLRNG =    RANGE_5_10_MHZ
#pragma config FPLLICLK =   PLL_POSC
#pragma config FPLLMULT =   MUL_50
#pragma config FPLLODIV =   DIV_2
#pragma config UPLLFSEL =   FREQ_24MHZ

/*** DEVCFG3 ***/
#pragma config USERID =     0xffff
#pragma config FMIIEN =     ON
#pragma config FETHIO =     ON
#pragma config PGL1WAY =    ON
#pragma config PMDL1WAY =   ON
#pragma config IOL1WAY =    ON
#pragma config FUSBIDIO =   ON

/*** BF1SEQ0 ***/

#pragma config TSEQ =       0xffff
#pragma config CSEQ =       0x0


/**
 * Configure Peripheral Bus Clocks (PIC32MZ)
 * Called by Config() during startup.
 */
void configure_peripheral_clocks(void) {
    // Unlock system
    SYSKEY = 0x00000000;
    SYSKEY = 0xAA996655;
    SYSKEY = 0x556699AA;
    
    // PBCLK1 (System Bus - CPU, Flash, Interrupts, DMA) - Always ON, no ON bit
    PB1DIVbits.PBDIV = PBCLK_2DIV;  // 100 MHz
    while (PB1DIVbits.PBDIVRDY == 0);
    
    // PBCLK2 (Communication Peripherals - UART, SPI, I2C)
    PB2DIVbits.ON = 1;
    PB2DIVbits.PBDIV = PBCLK_4DIV;  // 50 MHz
    while (PB2DIVbits.PBDIVRDY == 0);
    
    // PBCLK3 (Timers/PWM - Timer2-9, Input Capture, Output Compare)
    PB3DIVbits.ON = 1;
    PB3DIVbits.PBDIV = PBCLK_4DIV;  // 50 MHz
    while (PB3DIVbits.PBDIVRDY == 0);
    
    // PBCLK4 (Ports - GPIO operations)
    PB4DIVbits.ON = 1;
    PB4DIVbits.PBDIV = PBCLK_2DIV;  // 100 MHz
    while (PB4DIVbits.PBDIVRDY == 0);
    
    // PBCLK5 (Flash Controller, EBI, SQI)
    PB5DIVbits.ON = 1;
    PB5DIVbits.PBDIV = PBCLK_2DIV;  // 100 MHz
    while (PB5DIVbits.PBDIVRDY == 0);
    
    // PBCLK7 (ADC / Reference Clock)
    PB7DIVbits.ON = 1;
    PB7DIVbits.PBDIV = PBCLK_2DIV;  // 100 MHz
    while (PB7DIVbits.PBDIVRDY == 0);
    
    // PBCLK8 (USB, CAN, Ethernet)
    PB8DIVbits.ON = 1;
    PB8DIVbits.PBDIV = PBCLK_1DIV;  // 200 MHz
    while (PB8DIVbits.PBDIVRDY == 0);
    
// Configure Peripheral Module Disable (PMD) registers to enable/disable specific peripherals
// Peripheral Module Enable (0 = enabled, 1 = disabled)
    CFGCONbits.PMDLOCK = 0;
    PMD1 = 0x1001U;
    PMD2 = 0x3U;
    PMD3 = 0x1e201ffU;
    PMD4 = 0x0U;             //T1 = 1 ;T2=2 ; T3 =4; T4 = 8; etc.
    PMD5 = 0x301f3f35U;
    PMD6 = 0x10830001U;
    PMD7 = 0x500000U;
    PMD3CLR = _PMD3_OC2MD_MASK | _PMD3_OC3MD_MASK | _PMD3_OC5MD_MASK |
              _PMD3_OC6MD_MASK | _PMD3_OC7MD_MASK | _PMD3_OC8MD_MASK;
    PMD5CLR = _PMD5_U2MD_MASK;
    CFGCONbits.PMDLOCK = 1;
    CFGCONbits.OCACLK = 1;

    // Lock system
    SYSKEY = 0x33333333;

    // Set Priority Shadow Set Selection FOR ISR HANDLING
    PRISS = 0x76543210;  // Priority Shadow Set Selection

    /* Configure Prefetch, Wait States and ECC */
    PRECONbits.PREFEN = 3;
    PRECONbits.PFMWS = 3;
    CFGCONbits.ECCCON = 3;

}

void Config(void) {

    __builtin_disable_interrupts();

    configure_peripheral_clocks();
    OCR_Initialize();
    PINS_Initialize();
    CORETIMER_Initialize();
    TMR1_Initialize();
    UART2_Initialize();

    IEC5CLR = _IEC5_FCEIE_MASK;
    IFS5CLR = _IFS5_FCEIF_MASK;
    IPC41bits.FCEIP = 1;
    IPC41bits.FCEIS = 3;

    __builtin_enable_interrupts();
}