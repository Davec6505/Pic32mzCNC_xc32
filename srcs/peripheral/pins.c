#include <xc.h>
#include "pins.h"


void PPS_Setup(void)
{
    // Unlock system for PPS
    SYSKEY = 0x00000000;
    SYSKEY = 0xAA996655;
    SYSKEY = 0x556699AA;

    // Set RG9 as U4RX (function 6)
    U4RXR = 0b0001; // RG9 = 0b1010 per datasheet Table 11-2
    // Set RE3 as U4TX (output function 2)
    RPE3R = 0b0010; // U4TX = 0100 per Table 11-4

    // Lock system
    SYSKEY = 0x33333333;
}

void PINS_Initialize(void)
{
    ANSELA = 0;  // Set all pins of Port A to digital mode
    ANSELB = 0;  // Set all pins of Port B to digital mode
    ANSELC = 0;  // Set all pins of Port C to digital mode
    ANSELD = 0;  // Set all pins of Port D to digital mode
    ANSELE = 0;  // Set all pins of Port E to digital mode
    ANSELG = 0;  // Set all pins of Port G to digital mode

    TRISGbits.TRISG9 = 1;  // Set RG9 as input (U4RX)
    TRISEbits.TRISE3 = 0;  // Set RE3 as output (U4TX)

    TRISAbits.TRISA6 = 0;  // Set RA6 as output (example)
    LATAbits.LATA6 = 0;  // Initial state for RA6
    TRISAbits.TRISA7 = 0;  // Set RA7 as output (example)
    LATAbits.LATA7 = 0;  // Initial state for RA7

    PPS_Setup();  // Configure Peripheral Pin Select for UART4
}


