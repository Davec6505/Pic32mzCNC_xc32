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

    //LED1
    TRISAbits.TRISA6 = 0;  // Set RA6 as output (example)
    LATAbits.LATA6 = 0;  // Initial state for RA6
    //LED2
    TRISAbits.TRISA7 = 0;  // Set RA7 as output (example)
    LATAbits.LATA7 = 0;  // Initial state for RA7
    //LED3
    TRISEbits.TRISE0 = 0;  // Set RE0 as output (example)
    LATEbits.LATE0 = 0;  // Initial state for RE0
    //LED4
    TRISEbits.TRISE1 = 0;  // Set RE1 as output (example)
    LATEbits.LATE1 = 0;  // Initial state for RE1

    //SW1
    TRISDbits.TRISD10 = 1;  // Set RD10 as input (SW1)
    //SW2
    TRISDbits.TRISD11 = 1;  // Set RD11 as input (SW2)

    //X,Y,Z ENABLE
    TRISFbits.TRISF3 = 0;  // Set RF3 as output (X ENABLE)
    LATFbits.LATF3 = 0;  // Initial state for RF3

    //X STEP
    TRISDbits.TRISD0 = 0;  // Set RF12 as output (X STEP)
    LATDbits.LATD0 = 0;  // Initial state for RF12
    //Y STEP
    TRISFbits.TRISF13 = 0;  // Set RF13 as output (Y STEP)
    LATFbits.LATF13 = 0;  // Initial state for RF13
    //Z STEP
    TRISFbits.TRISF8 = 0;  // Set RF8 as output (Z STEP)
    LATFbits.LATF8 = 0;  // Initial state for RF8
    //A STEP

    //X DIR
    TRISFbits.TRISF12 = 0;  // Set RF12 as output (X DIR)
    LATFbits.LATF12 = 0;  // Initial state for RF12
    //Y DIR
    TRISBbits.TRISB15 = 0;  // Set RF13 as output (Y DIR)
    LATBbits.LATB15 = 0;  // Initial state for RF13
    //Z DIR
    TRISCbits.TRISC13 = 0;  // Set RF8 as output (Z DIR)
    LATCbits.LATC13 = 0;  // Initial state for RF8

    //X LIM
    TRISFbits.TRISF2 = 1;  // Set RD3 as input (X LIM)
    //Y LIM
    TRISBbits.TRISB8 = 1;  // Set RD4 as input (Y LIM)
    //Z LIM
    TRISBbits.TRISB10 = 1;  // Set RD5 as input (Z LIM)




    PPS_Setup();  // Configure Peripheral Pin Select for UART4
}



/* Function:
    uint32_t GPIO_PortRead ( GPIO_PORT port )

  Summary:
    Read all the I/O lines of the selected port.

  Description:
    This function reads the live data values on all the I/O lines of the
    selected port.  Bit values returned in each position indicate corresponding
    pin levels.
    1 = Pin is high.
    0 = Pin is low.

    This function reads the value regardless of pin configuration, whether it is
    set as as an input, driven by the GPIO Controller, or driven by a peripheral.

  Remarks:
    If the port has less than 32-bits, unimplemented pins will read as
    low (0).
    Implemented pins are Right aligned in the 32-bit return value.
*/
uint32_t GPIO_PortRead(GPIO_PORT port)
{
    return (*(volatile uint32_t *)(&PORTA + (port * 0x40U)));
}

// *****************************************************************************
/* Function:
    void GPIO_PortWrite (GPIO_PORT port, uint32_t mask, uint32_t value);

  Summary:
    Write the value on the masked I/O lines of the selected port.

  Remarks:
    See plib_gpio.h for more details.
*/
void GPIO_PortWrite(GPIO_PORT port, uint32_t mask, uint32_t value)
{
    *(volatile uint32_t *)(&LATA + (port * 0x40U)) = (*(volatile uint32_t *)(&LATA + (port * 0x40U)) & (~mask)) | (mask & value);
}

// *****************************************************************************
/* Function:
    uint32_t GPIO_PortLatchRead ( GPIO_PORT port )

  Summary:
    Read the latched value on all the I/O lines of the selected port.

  Remarks:
    See plib_gpio.h for more details.
*/
uint32_t GPIO_PortLatchRead(GPIO_PORT port)
{
    return (*(volatile uint32_t *)(&LATA + (port * 0x40U)));
}

// *****************************************************************************
/* Function:
    void GPIO_PortSet ( GPIO_PORT port, uint32_t mask )

  Summary:
    Set the selected IO pins of a port.

  Remarks:
    See plib_gpio.h for more details.
*/
void GPIO_PortSet(GPIO_PORT port, uint32_t mask)
{
    *(volatile uint32_t *)(&LATASET + (port * 0x40U)) = mask;
}

// *****************************************************************************
/* Function:
    void GPIO_PortClear ( GPIO_PORT port, uint32_t mask )

  Summary:
    Clear the selected IO pins of a port.

  Remarks:
    See plib_gpio.h for more details.
*/
void GPIO_PortClear(GPIO_PORT port, uint32_t mask)
{
    *(volatile uint32_t *)(&LATACLR + (port * 0x40U)) = mask;
}

// *****************************************************************************
/* Function:
    void GPIO_PortToggle ( GPIO_PORT port, uint32_t mask )

  Summary:
    Toggles the selected IO pins of a port.

  Remarks:
    See plib_gpio.h for more details.
*/
void GPIO_PortToggle(GPIO_PORT port, uint32_t mask)
{
    *(volatile uint32_t *)(&LATAINV + (port * 0x40U))= mask;
}

// *****************************************************************************
/* Function:
    void GPIO_PortInputEnable ( GPIO_PORT port, uint32_t mask )

  Summary:
    Enables selected IO pins of a port as input.

  Remarks:
    See plib_gpio.h for more details.
*/
void GPIO_PortInputEnable(GPIO_PORT port, uint32_t mask)
{
    *(volatile uint32_t *)(&TRISASET + (port * 0x40U)) = mask;
}

// *****************************************************************************
/* Function:
    void GPIO_PortOutputEnable ( GPIO_PORT port, uint32_t mask )

  Summary:
    Enables selected IO pins of a port as output(s).

  Remarks:
    See plib_gpio.h for more details.
*/
void GPIO_PortOutputEnable(GPIO_PORT port, uint32_t mask)
{
    *(volatile uint32_t *)(&TRISACLR + (port * 0x40U)) = mask;
}




