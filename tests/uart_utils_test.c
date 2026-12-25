#include "uart_utils.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static uint8_t transmitted[UART_OUTPUT_BUFFER_SIZE * 2U];
static size_t transmitted_count;
static size_t transmit_allowance;

bool UART4_TryWriteByte(uint8_t byte)
{
    if (transmit_allowance == 0) return false;
    assert(transmitted_count < sizeof(transmitted));
    transmitted[transmitted_count++] = byte;
    transmit_allowance--;
    return true;
}

int main(void)
{
    UART_TxStats stats;
    uint8_t full[UART_OUTPUT_BUFFER_SIZE];
    memset(full, 'x', sizeof(full));
    UART_Initialize();

    // Partial transmission resumes in order without losing queued responses.
    assert(UART_SendMessage("one"));
    assert(UART_SendOK());
    assert(transmitted_count == 0);
    transmit_allowance = 2;
    UART_Tasks();
    assert(transmitted_count == 2 && memcmp(transmitted, "on", 2) == 0);
    transmit_allowance = 100;
    UART_Tasks();
    assert(transmitted_count == 7 && memcmp(transmitted, "oneok\r\n", 7) == 0);

    // Full output queue rejects whole responses and records drop statistics.
    UART_Initialize();
    transmitted_count = 0;
    transmit_allowance = 0;
    assert(UART_Write(full, sizeof(full)));
    assert(!UART_SendOK());
    assert(!UART_WriteStatusReport((const uint8_t*)"status", 6));
    UART_GetTxStats(&stats);
    assert(stats.ok_attempted == 1 && stats.ok_dropped == 1);
    assert(stats.status_attempted == 1 && stats.status_dropped == 1);
    transmit_allowance = 2000;
    UART_Tasks();
    assert(UART_SendMessage("end"));
    assert(UART_SendOK());
    transmit_allowance = sizeof(transmitted);
    UART_Tasks();
    assert(transmitted_count == sizeof(full) + 7);
    assert(memcmp(transmitted, full, sizeof(full)) == 0);
    assert(memcmp(transmitted + sizeof(full), "endok\r\n", 7) == 0);

    // Error and alarm formatting succeeds; oversized printf output is rejected.
    UART_Initialize();
    transmitted_count = 0;
    transmit_allowance = sizeof(transmitted);
    assert(UART_SendError(11));
    assert(UART_SendAlarm(3));
    assert(transmitted_count == strlen("error:11\r\nALARM:3\r\n"));
    assert(memcmp(transmitted, "error:11\r\nALARM:3\r\n", transmitted_count) == 0);
    assert(!UART_Printf("%0512u", 1U));
    assert(transmitted_count == strlen("error:11\r\nALARM:3\r\n"));
    puts("UART utility tests passed");
    return 0;
}
