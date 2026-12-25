#include "uart_utils.h"
#include "uart4.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static uint8_t output_buffer[UART_OUTPUT_BUFFER_SIZE];
static size_t output_head;
static size_t output_tail;
static size_t output_count;
static UART_TxStats tx_stats;

void UART_ResetTxStats(void)
{
    memset(&tx_stats, 0, sizeof(tx_stats));
}

void UART_GetTxStats(UART_TxStats* out)
{
    *out = tx_stats;
}

void UART_Initialize(void)
{
    output_head = 0;
    output_tail = 0;
    output_count = 0;
    UART_ResetTxStats();
}

void UART_Tasks(void)
{
    while (output_count != 0 && UART4_TryWriteByte(output_buffer[output_tail])) {
        output_tail = (output_tail + 1U) % UART_OUTPUT_BUFFER_SIZE;
        output_count--;
    }
}

bool UART_Write(const uint8_t* msg, size_t len)
{
    if (msg == NULL || len == 0) return false;
    UART_Tasks();
    if (len > UART_OUTPUT_BUFFER_SIZE - output_count) return false;

    for (size_t i = 0; i < len; i++) {
        output_buffer[output_head] = msg[i];
        output_head = (output_head + 1U) % UART_OUTPUT_BUFFER_SIZE;
    }
    output_count += len;
    UART_Tasks();
    return true;
}

bool UART_Printf(const char* format, ...)
{
    char buffer[512];
    if (format == NULL) return false;
    va_list args;
    va_start(args, format);
    int len = vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    if (len <= 0 || (size_t)len >= sizeof(buffer)) return false;
    return UART_Write((const uint8_t*)buffer, (size_t)len);
}

bool UART_SendOK(void)
{
    static const uint8_t response[] = "ok\r\n";
    tx_stats.ok_attempted++;
    tx_stats.last_ok_tx_free = (uint32_t)(UART_OUTPUT_BUFFER_SIZE - output_count);
    if (!UART_Write(response, sizeof(response) - 1U)) {
        tx_stats.ok_dropped++;
        return false;
    }
    tx_stats.ok_enqueued++;
    return true;
}

bool UART_WriteStatusReport(const uint8_t* msg, size_t len)
{
    tx_stats.status_attempted++;
    tx_stats.last_status_tx_free = (uint32_t)(UART_OUTPUT_BUFFER_SIZE - output_count);
    tx_stats.last_status_len = len > UINT32_MAX ? UINT32_MAX : (uint32_t)len;
    if (!UART_Write(msg, len)) {
        tx_stats.status_dropped++;
        return false;
    }
    tx_stats.status_enqueued++;
    return true;
}

bool UART_SendError(uint8_t error_code)
{
    return UART_Printf("error:%u\r\n", (unsigned int)error_code);
}

bool UART_SendAlarm(uint8_t alarm_code)
{
    return UART_Printf("ALARM:%u\r\n", (unsigned int)alarm_code);
}

bool UART_SendMessage(const char* msg)
{
    return msg != NULL && UART_Write((const uint8_t*)msg, strlen(msg));
}
