#ifndef UART_UTILS_H
#define UART_UTILS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define UART_RX_CMD_MAX_BYTES 128U
#define UART_OUTPUT_BUFFER_SIZE 4096U

typedef struct {
    uint32_t ok_attempted;
    uint32_t ok_enqueued;
    uint32_t ok_dropped;
    uint32_t status_attempted;
    uint32_t status_enqueued;
    uint32_t status_dropped;
    uint32_t last_ok_tx_free;
    uint32_t last_status_tx_free;
    uint32_t last_status_len;
} UART_TxStats;

/* All functions are called by one foreground owner. Config() initializes UART4. */
/** Clear the output queue and transmission statistics. */
void UART_Initialize(void);

/** Move queued output bytes to UART4 until the hardware TX ring is full. */
void UART_Tasks(void);

/** Queue an entire nonempty byte message, or return false without queuing it. */
bool UART_Write(const uint8_t* msg, size_t len);

/** Format and queue a message, returning false if formatting or queuing fails. */
bool UART_Printf(const char* format, ...);

/** Queue a GRBL ok response and record whether it was accepted. */
bool UART_SendOK(void);

/** Queue a status report and record whether it was accepted. */
bool UART_WriteStatusReport(const uint8_t* msg, size_t len);

/** Format and queue a GRBL error response. */
bool UART_SendError(uint8_t error_code);

/** Format and queue a GRBL alarm message. */
bool UART_SendAlarm(uint8_t alarm_code);

/** Queue a null-terminated message; return false for null or output failure. */
bool UART_SendMessage(const char* msg);

/** Clear the transmission statistics. */
void UART_ResetTxStats(void);

/** Copy transmission statistics to the required non-null output object. */
void UART_GetTxStats(UART_TxStats* out);

#endif
