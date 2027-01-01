#ifndef PINS_H
#define PINS_H


#include "globals.h"




/*** Macros for LED1 pin ***/
#define LED1                  LATAbits.LATA6
#define LED1_Set()               (LATASET = (1U<<6))
#define LED1_Clear()             (LATACLR = (1U<<6))
#define LED1_Toggle()            (LATAINV= (1U<<6))
#define LED1_OutputEnable()      (TRISACLR = (1U<<6))
#define LED1_InputEnable()       (TRISASET = (1U<<6))
#define LED1_Get()               ((PORTA >> 6) & 0x1U)
#define LED1_GetLatch()          ((LATA >> 6) & 0x1U)
#define LED1_PIN                  GPIO_PIN_RA6

/*** Macros for LED2 pin ***/
#define LED2                  LATAbits.LATA7
#define LED2_Set()               (LATASET = (1U<<7))
#define LED2_Clear()             (LATACLR = (1U<<7))
#define LED2_Toggle()            (LATAINV= (1U<<7))
#define LED2_OutputEnable()      (TRISACLR = (1U<<7))
#define LED2_InputEnable()       (TRISASET = (1U<<7))
#define LED2_Get()               ((PORTA >> 7) & 0x1U)
#define LED2_GetLatch()          ((LATA >> 7) & 0x1U)
#define LED2_PIN                  GPIO_PIN_RA7

/*** Macros for LED3 pin ***/
#define LED3                  LATEbits.LATE0
#define LED3_Set()               (LATESET = (1U<<0))
#define LED3_Clear()             (LATECLR = (1U<<0))
#define LED3_Toggle()            (LATEINV= (1U<<0))
#define LED3_OutputEnable()      (TRISECLR = (1U<<0))
#define LED3_InputEnable()       (TRISESET = (1U<<0))
#define LED3_Get()               ((PORTE >> 0) & 0x1U)
#define LED3_GetLatch()          ((LATE >> 0) & 0x1U)
#define LED3_PIN                  GPIO_PIN_RE0

/*** Macros for LED4 pin ***/
#define LED4                  LATEbits.LATE1
#define LED4_Set()               (LATESET = (1U<<1))
#define LED4_Clear()             (LATECLR = (1U<<1))
#define LED4_Toggle()            (LATEINV= (1U<<1))
#define LED4_OutputEnable()      (TRISECLR = (1U<<1))
#define LED4_InputEnable()       (TRISESET = (1U<<1))
#define LED4_Get()               ((PORTE >> 1) & 0x1U)
#define LED4_GetLatch()          ((LATE >> 1) & 0x1U)
#define LED4_PIN                  GPIO_PIN_RE1


/*** Macros for SW1 pin ***/
#define SW1                  LATDbits.LATD10
#define SW1_Set()               (LATDSET = (1U<<10))
#define SW1_Clear()             (LATDCLR = (1U<<10))
#define SW1_Toggle()            (LATDINV= (1U<<10))
#define SW1_OutputEnable()      (TRISDCLR = (1U<<10))
#define SW1_InputEnable()       (TRISDSET = (1U<<10))
#define SW1_Get()               ((PORTD >> 10) & 0x1U)
#define SW1_GetLatch()          ((LATD >> 10) & 0x1U)
#define SW1_PIN                  GPIO_PIN_RD10

/*** Macros for SW2 pin ***/
#define SW2                  LATDbits.LATD11
#define SW2_Set()               (LATDSET = (1U<<11))
#define SW2_Clear()             (LATDCLR = (1U<<11))
#define SW2_Toggle()            (LATDINV= (1U<<11))
#define SW2_OutputEnable()      (TRISDCLR = (1U<<11))
#define SW2_InputEnable()       (TRISDSET = (1U<<11))
#define SW2_Get()               ((PORTD >> 11) & 0x1U)
#define SW2_GetLatch()          ((LATD >> 11) & 0x1U)
#define SW2_PIN                  GPIO_PIN_RD11



/*** Macros for Enable XYZA pin ***/
#define EnXYZA                  LATFbits.LATF3
#define EnXYZA_Set()               (LATFSET = (1U<<3))
#define EnXYZA_Clear()             (LATFCLR = (1U<<3))
#define EnXYZA_Toggle()            (LATFINV= (1U<<3))
#define EnXYZA_OutputEnable()      (TRISFCLR = (1U<<3))
#define EnXYZA_InputEnable()       (TRISFSET = (1U<<3))
#define EnXYZA_Get()               ((PORTF >> 3) & 0x1U)
#define EnXYZA_GetLatch()          ((LATF >> 3) & 0x1U)
#define EnXYZA_PIN                  GPIO_PIN_RF3

/*** Macros for Coolant pin ***/
#define Coolant                  LATBbits.LATB0
#define Coolant_Set()               (LATBSET = (1U<<0))
#define Coolant_Clear()             (LATBCLR = (1U<<0))
#define Coolant_Toggle()            (LATBINV= (1U<<0))
#define Coolant_OutputEnable()      (TRISBCLR = (1U<<0))
#define Coolant_InputEnable()       (TRISBSET = (1U<<0))
#define Coolant_Get()               ((PORTB >> 0) & 0x1U)
#define Coolant_GetLatch()          ((LATB >> 0) & 0x1U)
#define Coolant_PIN                  GPIO_PIN_RB0


/*** Macros for ESTOP pin ***/
#define ESTOP_Get()               ((PORTF >> 4) & 0x1U)
#define ESTOP_GetLatch()          ((LATF >> 4) & 0x1U)
#define ESTOP_PIN                  GPIO_PIN_RF4

#if defined(_EXTRA_PINS)
/*** Macros for PROBE_PIN pin ***/
#define PROBE_PIN_Get()               ((PORTF >> 3) & 0x1U)
#define PROBE_PIN_GetLatch()          ((LATF >> 3) & 0x1U)
#define PROBE_PIN_PIN                  GPIO_PIN_RF3



/*** Macros for Spindle pin ***/
#define Spindle_Get()               ((PORTE >> 3) & 0x1U)
#define Spindle_GetLatch()          ((LATE >> 3) & 0x1U)
#define Spindle_PIN                  GPIO_PIN_RE3
#endif // defined(_EXTRA_PINS)





/*** Macros for StepX pin ***/
#define StepX                  LATDbits.LATD0
#define StepX_Set()               (LATDSET = (1U<<0))
#define StepX_Clear()             (LATDCLR = (1U<<0))
#define StepX_Toggle()            (LATDINV= (1U<<0))
#define StepX_OutputEnable()      (TRISDCLR = (1U<<0))
#define StepX_InputEnable()       (TRISDSET = (1U<<0))
#define StepX_Get()               ((PORTD >> 0) & 0x1U)
#define StepX_GetLatch()          ((LATD >> 0) & 0x1U)
#define StepX_PIN                  GPIO_PIN_RD0

/*** Macros for StepY pin ***/
#define StepY                  LATFbits.LATF13
#define StepY_Set()               (LATFSET = (1U<<13))
#define StepY_Clear()             (LATFCLR = (1U<<13))
#define StepY_Toggle()            (LATFINV= (1U<<13))
#define StepY_OutputEnable()      (TRISFCLR = (1U<<13))
#define StepY_InputEnable()       (TRISFSET = (1U<<13))
#define StepY_Get()               ((PORTF >> 13) & 0x1U)
#define StepY_GetLatch()          ((LATF >> 13) & 0x1U)
#define StepY_PIN                  GPIO_PIN_RF13

/*** Macros for StepZ pin ***/
#define StepZ                  LATFbits.LATF8
#define StepZ_Set()               (LATFSET = (1U<<8))
#define StepZ_Clear()             (LATFCLR = (1U<<8))
#define StepZ_Toggle()            (LATFINV= (1U<<8))
#define StepZ_OutputEnable()      (TRISFCLR = (1U<<8))
#define StepZ_InputEnable()       (TRISFSET = (1U<<8))
#define StepZ_Get()               ((PORTF >> 8) & 0x1U)
#define StepZ_GetLatch()          ((LATF >> 8) & 0x1U)
#define StepZ_PIN                  GPIO_PIN_RF8

/*** Macros for StepA pin ***/
#if defined(_A_PIN)
#define StepA                  LATGbits.LATG1
#define StepA_Set()               (LATGSET = (1U<<1))
#define StepA_Clear()             (LATGCLR = (1U<<1))
#define StepA_Toggle()            (LATGINV= (1U<<1))
#define StepA_OutputEnable()      (TRISGCLR = (1U<<1))
#define StepA_InputEnable()       (TRISGSET = (1U<<1))
#define StepA_Get()               ((PORTG >> 1) & 0x1U)
#define StepA_GetLatch()          ((LATG >> 1) & 0x1U)
#define StepA_PIN                  GPIO_PIN_RG1
#endif // defined(_A_PIN)



/*** Macros for DirX pin ***/
#define DirX                  LATFbits.LATF12
#define DirX_Set()               (LATFSET = (1U<<12))
#define DirX_Clear()             (LATFCLR = (1U<<12))
#define DirX_Toggle()            (LATFINV= (1U<<12))
#define DirX_OutputEnable()      (TRISFCLR = (1U<<12))
#define DirX_InputEnable()       (TRISFSET = (1U<<12))
#define DirX_Get()               ((PORTF >> 12) & 0x1U)
#define DirX_GetLatch()          ((LATF >> 12) & 0x1U)
#define DirX_PIN                  GPIO_PIN_RF12

/*** Macros for DirY pin ***/
#define DirY                  LATBbits.LATB15
#define DirY_Set()               (LATBSET = (1U<<15))
#define DirY_Clear()             (LATBCLR = (1U<<15))
#define DirY_Toggle()            (LATBINV= (1U<<15))
#define DirY_OutputEnable()      (TRISBCLR = (1U<<15))
#define DirY_InputEnable()       (TRISBSET = (1U<<15))
#define DirY_Get()               ((PORTB >> 15) & 0x1U)
#define DirY_GetLatch()          ((LATB >> 15) & 0x1U)
#define DirY_PIN                  GPIO_PIN_RB15


/*** Macros for DirZ pin ***/
#define DirZ                  LATCbits.LATC13
#define DirZ_Set()               (LATCSET = (1U<<13))
#define DirZ_Clear()             (LATCCLR = (1U<<13))
#define DirZ_Toggle()            (LATCINV= (1U<<13))
#define DirZ_OutputEnable()      (TRISCCLR = (1U<<13))
#define DirZ_InputEnable()       (TRISCSET = (1U<<13))
#define DirZ_Get()               ((PORTC >> 13) & 0x1U)
#define DirZ_GetLatch()          ((LATC >> 13) & 0x1U)
#define DirZ_PIN                  GPIO_PIN_RC13

/*** Macros for DirA pin ***/
#if defined(_A_PIN)
#define DirA                  LATGbits.LATG12
#define DirA_Set()               (LATGSET = (1U<<12))
#define DirA_Clear()             (LATGCLR = (1U<<12))
#define DirA_Toggle()            (LATGINV= (1U<<12))
#define DirA_OutputEnable()      (TRISGCLR = (1U<<12))
#define DirA_InputEnable()       (TRISGSET = (1U<<12))
#define DirA_Get()               ((PORTG >> 12) & 0x1U)
#define DirA_GetLatch()          ((LATG >> 12) & 0x1U)
#define DirA_PIN                  GPIO_PIN_RG12
#endif // defined(_A_PIN)



/*** Macros for X_Min pin ***/
#define X_Min                  LATFbits.LATF2
#define X_Min_Set()               (LATFSET = (1U<<2))
#define X_Min_Clear()             (LATFCLR = (1U<<2))
#define X_Min_Toggle()            (LATFINV= (1U<<2))
#define X_Min_OutputEnable()      (TRISFCLR = (1U<<2))
#define X_Min_InputEnable()       (TRISFSET = (1U<<2))
#define X_Min_Get()               ((PORTF >> 2) & 0x1U)
#define X_Min_GetLatch()          ((LATF >> 2) & 0x1U)
#define X_Min_PIN                  GPIO_PIN_RF2

/*** Macros for Y_Min pin ***/
#define Y_Min                  LATBbits.LATB8
#define Y_Min_Set()               (LATBSET = (1U<<8))
#define Y_Min_Clear()             (LATBCLR = (1U<<8))
#define Y_Min_Toggle()            (LATBINV= (1U<<8))
#define Y_Min_OutputEnable()      (TRISBCLR = (1U<<8))
#define Y_Min_InputEnable()       (TRISBSET = (1U<<8))
#define Y_Min_Get()               ((PORTB >> 8) & 0x1U)
#define Y_Min_GetLatch()          ((LATB >> 8) & 0x1U)
#define Y_Min_PIN                  GPIO_PIN_RB8

/*** Macros for Z_Min pin ***/
#define Z_Min                  LATBbits.LATB10
#define Z_Min_Set()               (LATBSET = (1U<<10))
#define Z_Min_Clear()             (LATBCLR = (1U<<10))
#define Z_Min_Toggle()            (LATBINV= (1U<<10))
#define Z_Min_OutputEnable()      (TRISBCLR = (1U<<10))
#define Z_Min_InputEnable()       (TRISBSET = (1U<<10))
#define Z_Min_Get()               ((PORTB >> 10) & 0x1U)
#define Z_Min_GetLatch()          ((LATB >> 10) & 0x1U)
#define Z_Min_PIN                  GPIO_PIN_RB10

/*** Macros for A_Min pin ***/
#define A_Min                  LATAbits.LATA6
#if defined(_A_PIN)
#define A_Min_Set()               (LATASET = (1U<<6))
#define A_Min_Clear()             (LATACLR = (1U<<6))
#define A_Min_Toggle()            (LATAINV= (1U<<6))
#define A_Min_OutputEnable()      (TRISACLR = (1U<<6))
#define A_Min_InputEnable()       (TRISASET = (1U<<6))
#define A_Min_Get()               ((PORTA >> 6) & 0x1U)
#define A_Min_GetLatch()          ((LATA >> 6) & 0x1U)
#define A_Min_PIN                  GPIO_PIN_RA6

#endif // defined(_A_PIN)

/*** Macros for X_Max pin ***/
#if defined(_MAX_PINS)

#define X_Max                  LATAbits.LATA7
#define X_Max_Set()               (LATASET = (1U<<7))
#define X_Max_Clear()             (LATACLR = (1U<<7))
#define X_Max_Toggle()            (LATAINV= (1U<<7))
#define X_Max_OutputEnable()      (TRISACLR = (1U<<7))
#define X_Max_InputEnable()       (TRISASET = (1U<<7))
#define X_Max_Get()               ((PORTA >> 7) & 0x1U)
#define X_Max_GetLatch()          ((LATA >> 7) & 0x1U)
#define X_Max_PIN                  GPIO_PIN_RA7

/*** Macros for Y_Max pin ***/
#define Y_Max                  LATDbits.LATD0
#define Y_Max_Set()               (LATDSET = (1U<<0))
#define Y_Max_Clear()             (LATDCLR = (1U<<0))
#define Y_Max_Toggle()            (LATDINV= (1U<<0))
#define Y_Max_OutputEnable()      (TRISDCLR = (1U<<0))
#define Y_Max_InputEnable()       (TRISDSET = (1U<<0))
#define Y_Max_Get()               ((PORTD >> 0) & 0x1U)
#define Y_Max_GetLatch()          ((LATD >> 0) & 0x1U)
#define Y_Max_PIN                  GPIO_PIN_RD0

/*** Macros for Z_Max pin ***/
#define Z_Max                  LATDbits.LATD1
#define Z_Max_Set()               (LATDSET = (1U<<1))
#define Z_Max_Clear()             (LATDCLR = (1U<<1))
#define Z_Max_Toggle()            (LATDINV= (1U<<1))
#define Z_Max_OutputEnable()      (TRISDCLR = (1U<<1))
#define Z_Max_InputEnable()       (TRISDSET = (1U<<1))
#define Z_Max_Get()               ((PORTD >> 1) & 0x1U)
#define Z_Max_GetLatch()          ((LATD >> 1) & 0x1U)
#define Z_Max_PIN                  GPIO_PIN_RD1

/*** Macros for A_Max pin ***/
#define A_Max                  LATGbits.LATG12
#define A_Max_Set()               (LATGSET = (1U<<12))
#define A_Max_Clear()             (LATGCLR = (1U<<12))
#define A_Max_Toggle()            (LATGINV= (1U<<12))
#define A_Max_OutputEnable()      (TRISGCLR = (1U<<12))
#define A_Max_InputEnable()       (TRISGSET = (1U<<12))
#define A_Max_Get()               ((PORTG >> 12) & 0x1U)
#define A_Max_GetLatch()          ((LATG >> 12) & 0x1U)
#define A_Max_PIN                  GPIO_PIN_RG12

#endif // defined(_MAX_PINS)




#if defined(__TMC5160)

/*** Macros for TMC_CLK pin ***/
#define TMC_CLK_Get()               ((PORTE >> 5) & 0x1U)
#define TMC_CLK_GetLatch()          ((LATE >> 5) & 0x1U)
#define TMC_CLK_PIN                  GPIO_PIN_RE5

/*** Macros for SPI2_CS_X pin ***/
#define SPI2_CS_X_Set()               (LATASET = (1U<<1))
#define SPI2_CS_X_Clear()             (LATACLR = (1U<<1))
#define SPI2_CS_X_Toggle()            (LATAINV= (1U<<1))
#define SPI2_CS_X_OutputEnable()      (TRISACLR = (1U<<1))
#define SPI2_CS_X_InputEnable()       (TRISASET = (1U<<1))
#define SPI2_CS_X_Get()               ((PORTA >> 1) & 0x1U)
#define SPI2_CS_X_GetLatch()          ((LATA >> 1) & 0x1U)
#define SPI2_CS_X_PIN                  GPIO_PIN_RA1

/*** Macros for SPI2_CS_Y pin ***/
#define SPI2_CS_Y_Set()               (LATFSET = (1U<<13))
#define SPI2_CS_Y_Clear()             (LATFCLR = (1U<<13))
#define SPI2_CS_Y_Toggle()            (LATFINV= (1U<<13))
#define SPI2_CS_Y_OutputEnable()      (TRISFCLR = (1U<<13))
#define SPI2_CS_Y_InputEnable()       (TRISFSET = (1U<<13))
#define SPI2_CS_Y_Get()               ((PORTF >> 13) & 0x1U)
#define SPI2_CS_Y_GetLatch()          ((LATF >> 13) & 0x1U)
#define SPI2_CS_Y_PIN                  GPIO_PIN_RF13

/*** Macros for SPI2_CS_Z pin ***/
#define SPI2_CS_Z_Set()               (LATFSET = (1U<<12))
#define SPI2_CS_Z_Clear()             (LATFCLR = (1U<<12))
#define SPI2_CS_Z_Toggle()            (LATFINV= (1U<<12))
#define SPI2_CS_Z_OutputEnable()      (TRISFCLR = (1U<<12))
#define SPI2_CS_Z_InputEnable()       (TRISFSET = (1U<<12))
#define SPI2_CS_Z_Get()               ((PORTF >> 12) & 0x1U)
#define SPI2_CS_Z_GetLatch()          ((LATF >> 12) & 0x1U)
#define SPI2_CS_Z_PIN                  GPIO_PIN_RF12

/*** Macros for SPI2_CS_A pin ***/
#define SPI2_CS_A_Set()               (LATBSET = (1U<<12))
#define SPI2_CS_A_Clear()             (LATBCLR = (1U<<12))
#define SPI2_CS_A_Toggle()            (LATBINV= (1U<<12))
#define SPI2_CS_A_OutputEnable()      (TRISBCLR = (1U<<12))
#define SPI2_CS_A_InputEnable()       (TRISBSET = (1U<<12))
#define SPI2_CS_A_Get()               ((PORTB >> 12) & 0x1U)
#define SPI2_CS_A_GetLatch()          ((LATB >> 12) & 0x1U)
#define SPI2_CS_A_PIN                  GPIO_PIN_RB12

#endif // defined(__TMC5160)

// *****************************************************************************
/* GPIO Port

  Summary:
    Identifies the available GPIO Ports.

  Description:
    This enumeration identifies the available GPIO Ports.

  Remarks:
    The caller should not rely on the specific numbers assigned to any of
    these values as they may change from one processor to the next.

    Not all ports are available on all devices.  Refer to the specific
    device data sheet to determine which ports are supported.
*/


#define    GPIO_PORT_A  (0)
#define    GPIO_PORT_B  (1)
#define    GPIO_PORT_C  (2)
#define    GPIO_PORT_D  (3)
#define    GPIO_PORT_E  (4)
#define    GPIO_PORT_F  (5)
#define    GPIO_PORT_G  (6)
typedef uint32_t GPIO_PORT;

typedef enum
{
    GPIO_INTERRUPT_ON_MISMATCH,
    GPIO_INTERRUPT_ON_RISING_EDGE,
    GPIO_INTERRUPT_ON_FALLING_EDGE,
    GPIO_INTERRUPT_ON_BOTH_EDGES,
}GPIO_INTERRUPT_STYLE;

// *****************************************************************************
/* GPIO Port Pins

  Summary:
    Identifies the available GPIO port pins.

  Description:
    This enumeration identifies the available GPIO port pins.

  Remarks:
    The caller should not rely on the specific numbers assigned to any of
    these values as they may change from one processor to the next.

    Not all pins are available on all devices.  Refer to the specific
    device data sheet to determine which pins are supported.
*/


#define     GPIO_PIN_RA0  (0U)
#define     GPIO_PIN_RA1  (1U)
#define     GPIO_PIN_RA2  (2U)
#define     GPIO_PIN_RA3  (3U)
#define     GPIO_PIN_RA4  (4U)
#define     GPIO_PIN_RA5  (5U)
#define     GPIO_PIN_RA6  (6U)
#define     GPIO_PIN_RA7  (7U)
#define     GPIO_PIN_RA9  (9U)
#define     GPIO_PIN_RA10  (10U)
#define     GPIO_PIN_RA14  (14U)
#define     GPIO_PIN_RA15  (15U)
#define     GPIO_PIN_RB0  (16U)
#define     GPIO_PIN_RB1  (17U)
#define     GPIO_PIN_RB2  (18U)
#define     GPIO_PIN_RB3  (19U)
#define     GPIO_PIN_RB4  (20U)
#define     GPIO_PIN_RB5  (21U)
#define     GPIO_PIN_RB6  (22U)
#define     GPIO_PIN_RB7  (23U)
#define     GPIO_PIN_RB8  (24U)
#define     GPIO_PIN_RB9  (25U)
#define     GPIO_PIN_RB10  (26U)
#define     GPIO_PIN_RB11  (27U)
#define     GPIO_PIN_RB12  (28U)
#define     GPIO_PIN_RB13  (29U)
#define     GPIO_PIN_RB14  (30U)
#define     GPIO_PIN_RB15  (31U)
#define     GPIO_PIN_RC1  (33U)
#define     GPIO_PIN_RC2  (34U)
#define     GPIO_PIN_RC3  (35U)
#define     GPIO_PIN_RC4  (36U)
#define     GPIO_PIN_RC12  (44U)
#define     GPIO_PIN_RC13  (45U)
#define     GPIO_PIN_RC14  (46U)
#define     GPIO_PIN_RC15  (47U)
#define     GPIO_PIN_RD0  (48U)
#define     GPIO_PIN_RD1  (49U)
#define     GPIO_PIN_RD2  (50U)
#define     GPIO_PIN_RD3  (51U)
#define     GPIO_PIN_RD4  (52U)
#define     GPIO_PIN_RD5  (53U)
#define     GPIO_PIN_RD9  (57U)
#define     GPIO_PIN_RD10  (58U)
#define     GPIO_PIN_RD11  (59U)
#define     GPIO_PIN_RD12  (60U)
#define     GPIO_PIN_RD13  (61U)
#define     GPIO_PIN_RD14  (62U)
#define     GPIO_PIN_RD15  (63U)
#define     GPIO_PIN_RE0  (64U)
#define     GPIO_PIN_RE1  (65U)
#define     GPIO_PIN_RE2  (66U)
#define     GPIO_PIN_RE3  (67U)
#define     GPIO_PIN_RE4  (68U)
#define     GPIO_PIN_RE5  (69U)
#define     GPIO_PIN_RE6  (70U)
#define     GPIO_PIN_RE7  (71U)
#define     GPIO_PIN_RE8  (72U)
#define     GPIO_PIN_RE9  (73U)
#define     GPIO_PIN_RF0  (80U)
#define     GPIO_PIN_RF1  (81U)
#define     GPIO_PIN_RF2  (82U)
#define     GPIO_PIN_RF3  (83U)
#define     GPIO_PIN_RF4  (84U)
#define     GPIO_PIN_RF5  (85U)
#define     GPIO_PIN_RF8  (88U)
#define     GPIO_PIN_RF12  (92U)
#define     GPIO_PIN_RF13  (93U)
#define     GPIO_PIN_RG0  (96U)
#define     GPIO_PIN_RG1  (97U)
#define     GPIO_PIN_RG6  (102U)
#define     GPIO_PIN_RG7  (103U)
#define     GPIO_PIN_RG8  (104U)
#define     GPIO_PIN_RG9  (105U)
#define     GPIO_PIN_RG12  (108U)
#define     GPIO_PIN_RG13  (109U)
#define     GPIO_PIN_RG14  (110U)
#define     GPIO_PIN_RG15  (111U)

    /* This element should not be used in any of the GPIO APIs.
       It will be used by other modules or application to denote that none of the GPIO Pin is used */
#define    GPIO_PIN_NONE   (-1)

typedef uint32_t GPIO_PIN;


void PINS_Initialize(void);

// *****************************************************************************
// *****************************************************************************
// Section: GPIO Functions which operates on multiple pins of a port
// *****************************************************************************
// *****************************************************************************

uint32_t GPIO_PortRead(GPIO_PORT port);

void GPIO_PortWrite(GPIO_PORT port, uint32_t mask, uint32_t value);

uint32_t GPIO_PortLatchRead ( GPIO_PORT port );

void GPIO_PortSet(GPIO_PORT port, uint32_t mask);

void GPIO_PortClear(GPIO_PORT port, uint32_t mask);

void GPIO_PortToggle(GPIO_PORT port, uint32_t mask);

void GPIO_PortInputEnable(GPIO_PORT port, uint32_t mask);

void GPIO_PortOutputEnable(GPIO_PORT port, uint32_t mask);

// *****************************************************************************
// *****************************************************************************
// Section: GPIO Functions which operates on one pin at a time
// *****************************************************************************
// *****************************************************************************

static inline void GPIO_PinWrite(GPIO_PIN pin, bool value)
{
     uint32_t xvalue = (uint32_t)value;
    GPIO_PortWrite((pin>>4U), (uint32_t)(0x1U) << (pin & 0xFU), (xvalue) << (pin & 0xFU));
}

static inline bool GPIO_PinRead(GPIO_PIN pin)
{
    return ((((GPIO_PortRead((GPIO_PORT)(pin>>4U))) >> (pin & 0xFU)) & 0x1U) != 0U);
}

static inline bool GPIO_PinLatchRead(GPIO_PIN pin)
{
    return (((GPIO_PortLatchRead((GPIO_PORT)(pin>>4U)) >> (pin & 0xFU)) & 0x1U) != 0U);
}

static inline void GPIO_PinToggle(GPIO_PIN pin)
{
    GPIO_PortToggle((pin>>4U), (uint32_t)0x1U << (pin & 0xFU));
}

static inline void GPIO_PinSet(GPIO_PIN pin)
{
    GPIO_PortSet((pin>>4U), (uint32_t)0x1U << (pin & 0xFU));
}

static inline void GPIO_PinClear(GPIO_PIN pin)
{
    GPIO_PortClear((pin>>4U), (uint32_t)0x1U << (pin & 0xFU));
}

static inline void GPIO_PinInputEnable(GPIO_PIN pin)
{
    GPIO_PortInputEnable((pin>>4U), (uint32_t)0x1U << (pin & 0xFU));
}

static inline void GPIO_PinOutputEnable(GPIO_PIN pin)
{
    GPIO_PortOutputEnable((pin>>4U), (uint32_t)0x1U << (pin & 0xFU));
}




#endif // PINS_H