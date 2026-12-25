#ifndef PINS_H
#define PINS_H

#include <xc.h>

#define LED1                LATEbits.LATE7
#define LED1_Dir            TRISEbits.TRISE7
#define LED1_Set            LATESET
#define LED1_Clear          LATECLR
#define LED1_Mask           _LATE_LATE7_MASK
#define LED2                LATAbits.LATA9
#define LED2_Dir            TRISAbits.TRISA9
#define LED2_Input          PORTAbits.RA9
#define LED2_Set            LATASET
#define LED2_Clear          LATACLR
#define LED2_Mask           _LATA_LATA9_MASK

#define SW1                 PORTCbits.RC3
#define SW1_Dir             TRISCbits.TRISC3
#define SW2                 PORTBbits.RB0
#define SW2_Dir             TRISBbits.TRISB0

#define EN_StepX            LATGbits.LATG14
#define EN_StepX_Set        LATGSET
#define EN_StepX_Clear      LATGCLR
#define EN_StepX_Mask       _LATG_LATG14_MASK
#define EN_Step_PinDirX     TRISGbits.TRISG14
#define DIR_StepX           LATGbits.LATG12
#define DIR_StepX_Set       LATGSET
#define DIR_StepX_Clear     LATGCLR
#define DIR_StepX_Mask      _LATG_LATG12_MASK
#define DIR_Step_PinDirX    TRISGbits.TRISG12
#define PLS_StepX           LATDbits.LATD4
#define PLS_Step_PinDirX    TRISDbits.TRISD4

#define EN_StepY            LATGbits.LATG9
#define EN_StepY_Set        LATGSET
#define EN_StepY_Clear      LATGCLR
#define EN_StepY_Mask       _LATG_LATG9_MASK
#define EN_Step_PinDirY     TRISGbits.TRISG9
#define DIR_StepY           LATEbits.LATE2
#define DIR_StepY_Set       LATESET
#define DIR_StepY_Clear     LATECLR
#define DIR_StepY_Mask      _LATE_LATE2_MASK
#define DIR_Step_PinDirY    TRISEbits.TRISE2
#define PLS_StepY           LATDbits.LATD5
#define PLS_Step_PinDirY    TRISDbits.TRISD5

#define EN_StepZ            LATEbits.LATE4
#define EN_StepZ_Set        LATESET
#define EN_StepZ_Clear      LATECLR
#define EN_StepZ_Mask       _LATE_LATE4_MASK
#define EN_Step_PinDirZ     TRISEbits.TRISE4
#define DIR_StepZ           LATGbits.LATG15
#define DIR_StepZ_Set       LATGSET
#define DIR_StepZ_Clear     LATGCLR
#define DIR_StepZ_Mask      _LATG_LATG15_MASK
#define DIR_Step_PinDirZ    TRISGbits.TRISG15
#define PLS_StepZ           LATFbits.LATF0
#define PLS_Step_PinDirZ    TRISFbits.TRISF0

#define EN_StepA            LATAbits.LATA5
#define EN_StepA_Set        LATASET
#define EN_StepA_Clear      LATACLR
#define EN_StepA_Mask       _LATA_LATA5_MASK
#define EN_Step_PinDirA     TRISAbits.TRISA5
#define DIR_StepA           LATEbits.LATE5
#define DIR_StepA_Set       LATESET
#define DIR_StepA_Clear     LATECLR
#define DIR_StepA_Mask      _LATE_LATE5_MASK
#define DIR_Step_PinDirA    TRISEbits.TRISE5
#define PLS_StepA           LATFbits.LATF1
#define PLS_Step_PinDirA    TRISFbits.TRISF1

#define OC6_PinLatch        LATGbits.LATG1
#define OC6_PinDir          TRISGbits.TRISG1
#define OC8_PinLatch        LATEbits.LATE3
#define OC8_PinDir          TRISEbits.TRISE3

#define X_Min_Limit         PORTFbits.RF3
#define X_Min_Limit_Dir     TRISFbits.TRISF3
#define Y_Min_Limit         PORTBbits.RB15
#define Y_Min_Limit_Dir     TRISBbits.TRISB15
#define Z_Min_Limit         PORTBbits.RB1
#define Z_Min_Limit_Dir     TRISBbits.TRISB1

#define UART2_TX_Dir        TRISEbits.TRISE8
#define UART2_RX_Dir        TRISEbits.TRISE9

void PPS_Setup(void);
void PINS_Initialize(void);

#endif
