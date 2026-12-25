#ifndef UART4_H
#define UART4_H

/**
 * @file uart4.h
 * @brief UART4 peripheral header file
 * @author David Coetzee
 * @date 2024-06-18
 * @version 1.0
 * @details This header file contains the declaration of the UART4 initialization function and relevant macros for configuring the UART4 peripheral.
 */

 

 #include "initialize.h"
 #include "pins.h"
 #include <xc.h>
 #include <stdbool.h>
 #include "globals.h"

#define UART_RXFIFO_DEPTH       (8U)


#define    UART_PARITY_NONE   (0x00U)
#define    UART_PARITY_EVEN   (0x02U)
#define    UART_PARITY_ODD    (0x04U)
/* Force the compiler to reserve 32-bit space for each enum */
#define    UART_PARITY_INVALID  (0xFFFFFFFFU)
typedef uint32_t UART_PARITY;


#define    UART_DATA_8_BIT    (0x00U)
#define    UART_DATA_9_BIT    (0x06U)

/* Force the compiler to reserve 32-bit memory for each enum */
#define    UART_DATA_INVALID  (0xFFFFFFFFU)

typedef uint32_t UART_DATA;

#define    UART_STOP_1_BIT   (0x00U)
#define    UART_STOP_2_BIT   (0x01U)

    /* Force the compiler to reserve 32-bit memory for each enum */
#define    UART_STOP_INVALID  (0xFFFFFFFFU)

typedef uint32_t UART_STOP;

struct UART_X_Buffer {
    volatile uint8_t *buffer;
    volatile uint16_t head;
    volatile uint16_t tail;
    uint16_t size;
    int8_t error;
    uint8_t has_data:1;
    uint8_t reserved:7;
};

enum UART_X_Error {
    UART_X_ERROR_NONE = 0,
    UART_X_ERROR_OVERFLOW = 1,
    UART_X_ERROR_UNDERFLOW = 2,
    UART_X_ERROR_INVALID = 0xFF
};




void UART4_Initialize(void);

void UART4_Write(const uint8_t *data, uint16_t len);
/* Immediate enqueue; false means the TX ring is full. Foreground only. */
bool UART4_TryWriteByte(uint8_t byte);
int UART4_WriteAvailable(void);
/* This helper uses UART4_Write and may block when the TX ring is full. */
void UART4_TransmitReadBuffer(void);
void UART4_TX_InterruptHandler(void);
void UART4_RX_InterruptHandler(void);



/* The RX ISR intercepts reset, status, hold, and cycle-start characters.
 * Other bytes enter the ring; one foreground consumer owns the reads.
 * Availability is a snapshot; the 1024-byte ring holds up to 1023 bytes.
 * Reads return immediately and do not depend on receiver idle state. */
int UART4_ReadAvailable(void);
/* Usable free RX slots at the time of the snapshot. */
uint16_t UART4_ReadFree(void);
/* Bytes before delimiter, or -1 if absent. NULL returns total available.
 * The delimiter is not consumed or included in the count. */
int16_t UART4_ReadAvailableUntil(const uint8_t *ch);
/* Returns 0..255, or -1 when empty. */
int16_t UART4_ReadByte(void);
/* Copies at most len bytes from the initial availability snapshot. */
uint16_t UART4_ReadBuffer(uint8_t *data,uint16_t len);

/* Atomically take realtime events intercepted by the RX interrupt. */
uint8_t UART4_TakeRealtime(void);

/* Sticky status: bytes may have been lost or corrupted; flags are not
 * associated with individual bytes. The foreground decides how to recover.
 * Only the foreground consumer may acknowledge these flags. */
#define UART4_RX_ERROR_SOFTWARE_OVERFLOW (1U << 0)
#define UART4_RX_ERROR_HARDWARE_OVERRUN  (1U << 1)
#define UART4_RX_ERROR_FRAMING          (1U << 2)
#define UART4_RX_ERROR_PARITY           (1U << 3)
uint8_t UART4_RX_ErrorsGet(void);
uint8_t UART4_RX_ErrorsGetAndClear(void);
bool UART4_RX_Overflowed(void);
void UART4_RX_InterruptHandler(void);

// UART4 FAULT functions
void UART4_FAULT_InterruptHandler(void);

#endif // UART4_H