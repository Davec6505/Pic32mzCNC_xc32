#include "pins.h"

#define PPS_U2RX_RE9 13U
#define PPS_U2TX_RE8 2U
#define PPS_OC2_RD5 11U
#define PPS_OC3_RF1 11U
#define PPS_OC5_RD4 11U
#define PPS_OC6_RG1 12U
#define PPS_OC7_RF0 12U
#define PPS_OC8_RE3 12U

void PPS_Setup(void)
{
    SYSKEY = 0x00000000;
    SYSKEY = 0xAA996655;
    SYSKEY = 0x556699AA;

    CFGCONbits.IOLOCK = 0;
    U2RXR = PPS_U2RX_RE9;
    RPE8R = PPS_U2TX_RE8;
    RPD4R = PPS_OC5_RD4;
    RPD5R = PPS_OC2_RD5;
    RPF0R = PPS_OC7_RF0;
    RPF1R = PPS_OC3_RF1;
    RPG1R = PPS_OC6_RG1;
    RPE3R = PPS_OC8_RE3;

    CFGCONbits.IOLOCK = 1;
    SYSKEY = 0x33333333;
}

void PINS_Initialize(void)
{
    ANSELA = 0;
    ANSELB = 0;
    ANSELC = 0;
    ANSELD = 0;
    ANSELE = 0;
    ANSELG = 0;

    UART2_RX_Dir = 1;
    UART2_TX_Dir = 0;

    LED1 = 0;
    LED2 = 0;
    LED1_Dir = 0;
    LED2_Dir = 0;
    SW1_Dir = 1;
    SW2_Dir = 1;

    EN_StepX = 1;
    EN_StepY = 1;
    EN_StepZ = 1;
    EN_StepA = 1;
    EN_Step_PinDirX = 0;
    EN_Step_PinDirY = 0;
    EN_Step_PinDirZ = 0;
    EN_Step_PinDirA = 0;

    PLS_StepX = 0;
    PLS_StepY = 0;
    PLS_StepZ = 0;
    PLS_StepA = 0;
    OC6_PinLatch = 0;
    OC8_PinLatch = 0;
    PLS_Step_PinDirX = 0;
    PLS_Step_PinDirY = 0;
    PLS_Step_PinDirZ = 0;
    PLS_Step_PinDirA = 0;
    OC6_PinDir = 0;
    OC8_PinDir = 0;

    DIR_StepX = 0;
    DIR_StepY = 0;
    DIR_StepZ = 0;
    DIR_StepA = 0;
    DIR_Step_PinDirX = 0;
    DIR_Step_PinDirY = 0;
    DIR_Step_PinDirZ = 0;
    DIR_Step_PinDirA = 0;

    X_Min_Limit_Dir = 1;
    Y_Min_Limit_Dir = 1;
    Z_Min_Limit_Dir = 1;

    PPS_Setup();
}
