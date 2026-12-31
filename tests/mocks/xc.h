#ifndef TEST_XC_H
#define TEST_XC_H

#include <stdint.h>

#define __builtin_disable_interrupts() 0U
#define __builtin_mtc0(reg, sel, value) ((void)(value))

typedef struct {
    unsigned URXDA, FERR, PERR, OERR, UTXBF;
} test_uart_status;
typedef struct { unsigned U4RXIP, U4RXIS; } test_ipc42;
typedef struct { unsigned U4TXIP, U4TXIS; } test_ipc43;

extern test_uart_status U4STAbits;
extern test_ipc42 IPC42bits;
extern test_ipc43 IPC43bits;
extern uint32_t U4MODECLR, U4STASET, U4STACLR, U4BRG, U4MODE;
extern uint32_t IEC5, IEC5CLR, IEC5SET, IFS5CLR, IFS5SET, U4MODESET, U4TXREG;
uint8_t test_uart_read(void);
#define U4RXREG test_uart_read()

extern uint32_t LATDSET, LATDCLR, LATFSET, LATFCLR, LATGSET, LATGCLR;
extern uint32_t LATBSET, LATBCLR, LATCSET, LATCCLR;



#define _U4MODE_ON_MASK       0x8000U
#define _U4MODE_LPBACK_MASK   0x0040U
#define _U4MODE_PDSEL_MASK    0x0006U
#define _U4MODE_STSEL_MASK    0x0001U
#define _U4STA_UTXEN_MASK     0x0400U
#define _U4STA_URXEN_MASK     0x1000U
#define _U4STA_UTXISEL1_MASK  0x8000U
#define _U4STA_URXISEL_MASK   0x00C0U
#define _U4STA_OERR_MASK      0x0002U
#define _IEC5_U4EIE_MASK      0x0400U
#define _IEC5_U4RXIE_MASK     0x0800U
#define _IEC5_U4TXIE_MASK     0x1000U
#define _IFS5_U4RXIF_MASK     0x0800U
#define _IFS5_U4TXIF_MASK     0x1000U
#define _IFS5_U4EIF_MASK      0x0400U




#endif
