#include <xc.h>
#include <sys/attribs.h>
#include "pins.h"
#include "uart4.h"
#include "peripheral/plib_coretimer.h"
#include "peripheral/tmr1.h"


// DEVCFG3 - Device Configuration Register 3
#pragma config USERID = 0xFFFF          // User ID bits (default = 0xFFFF)
#pragma config FMIIEN = OFF             // Ethernet RMII/MII Enable (OFF = RMII mode)
#pragma config FETHIO = OFF             // Ethernet I/O pins (OFF = Default/alternate Ethernet I/O)
#pragma config PGL1WAY = OFF            // Permission Group Lock (OFF = Allow multiple reconfigurations)
#pragma config PMDL1WAY = OFF           // Peripheral Module Disable (OFF = Allow multiple reconfigurations)
#pragma config IOL1WAY = OFF            // Peripheral Pin Select (OFF = Allow multiple reconfigurations)
#pragma config FUSBIDIO = OFF           // USB USBID pin (OFF = Controlled by port I/O)

// DEVCFG2 - System PLL Configuration (24MHz crystal → 200MHz system clock)
#pragma config FPLLICLK = PLL_POSC      // PLL Input Clock (POSC = Primary Oscillator 24MHz)
#pragma config FPLLIDIV = DIV_3         // PLL Input Divider (24MHz ÷ 3 = 8MHz to PLL)
#pragma config FPLLRNG = RANGE_5_10_MHZ // PLL Input Range (5-10 MHz range for 8MHz input)
#pragma config FPLLMULT = MUL_50        // PLL Multiplier (8MHz × 50 = 400MHz VCO)
#pragma config FPLLODIV = DIV_2         // PLL Output Divider (400MHz ÷ 2 = 200MHz system clock)

// DEVCFG1 - Clock Configuration and Watchdog Timer
#pragma config FNOSC = SPLL             // Oscillator Selection (SPLL = System PLL for 200MHz operation)
#pragma config POSCMOD = EC           // Primary Oscillator (EC = External clock/oscillator mode)
#pragma config FCKSM = CSECME           // Clock Switching (CSECME = Clock switch enabled, monitor enabled)
#pragma config FWDTEN = OFF             // Watchdog Timer (OFF = Disabled, prevents unexpected resets)
#pragma config FDMTEN = OFF             // Deadman Timer (OFF = Disabled)
#pragma config DMTINTV = WIN_127_128    // Deadman Timer Window (127/128)
#pragma config WDTSPGM = STOP           // Watchdog during programming (STOP = Stops during programming)
#pragma config WINDIS = NORMAL          // Watchdog Window Mode (NORMAL = Normal watchdog mode)
#pragma config FWDTWINSZ = WINSZ_25     // Watchdog Window Size (25%)
#pragma config DMTCNT = DMT31           // Deadman Timer Count (DMT31)
#pragma config OSCIOFNC = OFF           // CLKO Output (OFF = Disabled on OSCO pin)

// DEVCFG0 - Debug and Boot Configuration
#pragma config DEBUG = OFF               // Debugger Enable (ON = Debugging enabled for MPLAB/ICD)
#pragma config JTAGEN = OFF             // JTAG Port (OFF = JTAG disabled)
#pragma config ICESEL = ICS_PGx2        // ICD/ICE Pins (ICS_PGx2 = Communicate on PGEC2/PGED2)
#pragma config TRCEN = OFF              // Trace Enable (OFF = Trace port disabled)
#pragma config BOOTISA = MIPS32         // Boot ISA (MIPS32 = Boot in MIPS32 mode)
#pragma config FECCCON = OFF_UNLOCKED   // ECC Control (OFF_UNLOCKED = Flash ECC disabled)
#pragma config FSLEEP = OFF             // Flash Sleep Mode (OFF = Flash powered during Sleep mode)
#pragma config DBGPER = PG_ALL          // Debug Access (PG_ALL = Allow debug access to all regions)
#pragma config SMCLR = MCLR_NORM        // Soft Master Clear (MCLR_NORM = Normal MCLR functionality)
#pragma config SOSCGAIN = GAIN_2X       // Secondary Oscillator Gain (GAIN_2X = 2x gain mode)
#pragma config SOSCBOOST = ON           // Secondary Oscillator Boost (ON = Boost enabled)
#pragma config POSCGAIN = GAIN_2X       // Primary Oscillator Gain (GAIN_2X = 2x gain mode)
#pragma config POSCBOOST = ON           // Primary Oscillator Boost (ON = Boost enabled for faster startup)
#pragma config EJTAGBEN = NORMAL        // EJTAG Boot (NORMAL = Normal EJTAG functionality)
#pragma config CP = OFF                 // Code Protect (OFF = Code protection disabled)

/**
 * Configure Peripheral Bus Clocks (PIC32MZ)
 * Called early in startup before main()
 */
void configure_peripheral_clocks(void) {
    // Unlock system
    SYSKEY = 0x00000000;
    SYSKEY = 0xAA996655;
    SYSKEY = 0x556699AA;
    
    // PBCLK1 (System Bus - CPU, Flash, Interrupts, DMA) - Always ON, no ON bit
    PB1DIVbits.PBDIV = 1;  // 100 MHz
    while (PB1DIVbits.PBDIVRDY == 0);
    
    // PBCLK2 (Communication Peripherals - UART, SPI, I2C)
    PB2DIVbits.ON = 1;
    PB2DIVbits.PBDIV = 3;  // 50 MHz
    while (PB2DIVbits.PBDIVRDY == 0);
    
    // PBCLK3 (Timers/PWM - Timer2-9, Input Capture, Output Compare)
    PB3DIVbits.ON = 1;
    PB3DIVbits.PBDIV = 3;  // 50 MHz
    while (PB3DIVbits.PBDIVRDY == 0);
    
    // PBCLK4 (Ports - GPIO operations)
    PB4DIVbits.ON = 1;
    PB4DIVbits.PBDIV = 1;  // 100 MHz
    while (PB4DIVbits.PBDIVRDY == 0);
    
    // PBCLK5 (Flash Controller, EBI, SQI)
    PB5DIVbits.ON = 1;
    PB5DIVbits.PBDIV = 1;  // 100 MHz
    while (PB5DIVbits.PBDIVRDY == 0);
    
    // PBCLK7 (ADC / Reference Clock)
    PB7DIVbits.ON = 1;
    PB7DIVbits.PBDIV = 1;  // 100 MHz
    while (PB7DIVbits.PBDIVRDY == 0);
    
    // PBCLK8 (USB, CAN, Ethernet)
    PB8DIVbits.ON = 1;
    PB8DIVbits.PBDIV = 0;  // 200 MHz
    while (PB8DIVbits.PBDIVRDY == 0);
    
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
    CORETIMER_Initialize();
    PINS_Initialize();
    UART4_Initialize();
    TMR1_Initialize();


    __builtin_enable_interrupts();
}