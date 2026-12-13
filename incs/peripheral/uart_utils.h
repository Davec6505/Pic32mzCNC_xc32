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
void UART_Initialize(void);
void UART_Tasks(void);
bool UART_Write(const uint8_t* msg, size_t len);
bool UART_Printf(const char* format, ...);
bool UART_SendOK(void);
bool UART_WriteStatusReport(const uint8_t* msg, size_t len);
bool UART_SendError(uint8_t error_code);
bool UART_SendAlarm(uint8_t alarm_code);
bool UART_SendMessage(const char* msg);
void UART_ResetTxStats(void);
/* out must point to a valid UART_TxStats object. */
void UART_GetTxStats(UART_TxStats* out);

#endif
