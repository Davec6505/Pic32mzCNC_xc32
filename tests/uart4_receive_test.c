#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../srcs/peripheral/uart4.c"
#include "coretimer.h"

test_uart_status U4STAbits;
test_ipc42 IPC42bits;
test_ipc43 IPC43bits;
uint32_t U4MODECLR, U4STASET, U4STACLR, U4BRG, U4MODE;
uint32_t IEC5, IEC5CLR, IEC5SET, IFS5CLR, IFS5SET, U4MODESET, U4TXREG;
CNC_RuntimeState cnc_runtime;

static uint8_t fifo[UART_RXFIFO_DEPTH];
static unsigned fifo_pos, fifo_len;

uint8_t test_uart_read(void) {
    uint8_t byte = fifo[fifo_pos++];
    U4STAbits.URXDA = fifo_pos < fifo_len;
    return byte;
}

static void receive(const uint8_t *data, unsigned len) {
    assert(len <= sizeof fifo);
    memcpy(fifo, data, len);
    fifo_pos = 0;
    fifo_len = len;
    U4STAbits.URXDA = len != 0;
    UART4_RX_InterruptHandler();
}

static void reset_test(void) {
    uart4_rx_s.head = uart4_rx_s.tail = 0;
    uart4_tx_s.head = uart4_tx_s.tail = 0;
    uart4_rx_errors = 0;
    memset(&U4STAbits, 0, sizeof U4STAbits);
    IEC5 = IEC5CLR = IEC5SET = U4STACLR = 0;
    cnc_runtime.execute = 0U;
}

static void test_raw_reads_and_wrap(void) {
    uint8_t chunk[8], out[8];
    reset_test();
    assert(UART4_ReadAvailable() == 0);
    assert(UART4_ReadFree() == UART4_RX_BUFFER_SIZE - 1);
    assert(UART4_ReadByte() == -1);
    uart4_rx_s.head = uart4_rx_s.tail = UART4_RX_BUFFER_SIZE - 4U;
    for (unsigned start = 0; start < 256; start += 8) {
        for (unsigned i = 0; i < 8; i++) {
            chunk[i] = (uint8_t)(start + i);
            if (chunk[i] == CMD_STATUS_REPORT || chunk[i] == CMD_CYCLE_START ||
                chunk[i] == CMD_FEED_HOLD || chunk[i] == CMD_RESET ||
                chunk[i] == CMD_JOG_CANCEL)
                chunk[i] = 'A';
        }
        receive(chunk, 8);
        assert(UART4_ReadAvailable() == 8);
        assert(UART4_ReadBuffer(out, 3) == 3);
        assert(memcmp(out, chunk, 3) == 0);
        for (unsigned i = 3; i < 8; i++) {
            assert(UART4_ReadByte() == chunk[i]);
        }
    }
    assert(UART4_ReadAvailable() == 0);
    assert(UART4_ReadBuffer(out, sizeof out) == 0);
}

static void test_realtime_interception(void) {
    const uint8_t bytes[] = { 'G', CMD_STATUS_REPORT, '1', CMD_FEED_HOLD,
                              CMD_CYCLE_START, CMD_RESET, '\n' };
    const uint8_t damaged[] = { CMD_RESET };
    uint8_t out[3];

    /* Realtime events must reach runtime without entering the G-code line. */
    reset_test();
    CNC_ExecuteSet(EXEC_ALARM);
    receive(bytes, sizeof bytes);
    assert(UART4_ReadBuffer(out, sizeof out) == sizeof out);
    assert(memcmp(out, "G1\n", sizeof out) == 0);

    assert(CNC_ExecuteTake(EXEC_STATUS_REPORT) == EXEC_STATUS_REPORT);
    assert(CNC_ExecuteTake(EXEC_FEED_HOLD) == EXEC_FEED_HOLD);
    assert(CNC_ExecuteTake(EXEC_CYCLE_START) == EXEC_CYCLE_START);
    assert(CNC_ExecuteTake(EXEC_RESET) == EXEC_RESET);
    assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));
    assert(CNC_ExecuteTake(EXEC_RESET) == 0U);

    /* A damaged reset character must not become a realtime event. */
    reset_test();
    U4STAbits.FERR = 1;
    receive(damaged, sizeof damaged);
    assert(cnc_runtime.execute == 0U);
    assert(UART4_RX_ErrorsGet() == UART4_RX_ERROR_FRAMING);

    /* Reset must still be intercepted when the normal RX buffer is full. */
    reset_test();
    uart4_rx_s.head = UART4_RX_BUFFER_SIZE - 1U;
    receive(bytes + 5, 1);
    assert(CNC_ExecuteTake(EXEC_RESET) == EXEC_RESET);
    assert(UART4_RX_ErrorsGet() == 0);

    /* Jog cancel stops a jog like a feed hold, is ignored otherwise, and never
     * enters the G-code line. */
    const uint8_t jog_cancel[] = { CMD_JOG_CANCEL };
    reset_test();
    cnc_runtime.state = STATE_JOG;
    receive(jog_cancel, sizeof jog_cancel);
    assert(CNC_ExecuteTake(EXEC_FEED_HOLD) == EXEC_FEED_HOLD);
    assert(UART4_ReadAvailable() == 0);
    cnc_runtime.state = STATE_CYCLE;
    receive(jog_cancel, sizeof jog_cancel);
    assert(cnc_runtime.execute == 0U);
    assert(UART4_ReadAvailable() == 0);
    cnc_runtime.state = STATE_IDLE;
}

static void test_delimiter(void) {
    const uint8_t bytes[] = { 'a', 0, 'b' };
    const uint8_t nul = 0, absent = '\n';
    reset_test();
    receive(bytes, sizeof bytes);
    assert(UART4_ReadAvailableUntil(NULL) == 3);
    assert(UART4_ReadAvailableUntil(&nul) == 1);
    assert(UART4_ReadAvailableUntil(&absent) == -1);
    assert(UART4_ReadByte() == 'a');
    assert(UART4_ReadAvailableUntil(&nul) == 0);
    assert(UART4_ReadByte() == 0);
}

static void test_snapshot_and_wrapped_delimiter(void) {
    const uint8_t bytes[] = { 'x', 'y' };
    const uint8_t newline = '\n';
    uint8_t out[2];
    reset_test();
    uart4_rx_s.head = uart4_rx_s.tail = UART4_RX_BUFFER_SIZE - 1U;
    receive(bytes, sizeof bytes);
    int available = UART4_ReadAvailable();
    receive(&newline, 1);
    assert(UART4_ReadAvailableUntil(&newline) == 2);
    assert(UART4_ReadBuffer(out, (uint16_t)available) == 2);
    assert(memcmp(out, bytes, 2) == 0);
    assert(UART4_ReadByte() == '\n');
}

static void test_overflow_and_errors(void) {
    uint8_t bytes[8] = {0};
    reset_test();
    for (unsigned i = 0; i < (UART4_RX_BUFFER_SIZE - 1U) / 8U; i++) receive(bytes, 8);
    receive(bytes, 7);
    assert(UART4_ReadAvailable() == UART4_RX_BUFFER_SIZE - 1);
    assert(UART4_ReadFree() == 0);
    receive(bytes, 1);
    assert(UART4_ReadAvailable() == UART4_RX_BUFFER_SIZE - 1);
    assert(UART4_RX_Overflowed());
    receive(bytes, 1);
    assert(UART4_RX_ErrorsGet() == UART4_RX_ERROR_SOFTWARE_OVERFLOW);
    IEC5 = _IEC5_U4RXIE_MASK;
    assert(UART4_RX_ErrorsGetAndClear() == UART4_RX_ERROR_SOFTWARE_OVERFLOW);
    assert(IEC5CLR == _IEC5_U4RXIE_MASK);
    assert(IEC5SET == _IEC5_U4RXIE_MASK);
    assert(UART4_RX_ErrorsGet() == 0);
    receive(bytes, 1);
    assert(UART4_RX_ErrorsGet() == UART4_RX_ERROR_SOFTWARE_OVERFLOW);

    reset_test();
    U4STAbits.OERR = 1;
    U4STAbits.FERR = 1;
    U4STAbits.PERR = 1;
    receive(bytes, 3);
    assert(UART4_ReadAvailable() == 3);
    assert(U4STACLR == _U4STA_OERR_MASK);
    assert(UART4_RX_ErrorsGet() == (UART4_RX_ERROR_HARDWARE_OVERRUN |
           UART4_RX_ERROR_FRAMING | UART4_RX_ERROR_PARITY));
    assert(UART4_RX_ErrorsGetAndClear() != 0);
    assert(IEC5SET == 0);
}

static void test_large_buffer_read(void) {
    uint8_t bytes[8] = {0};
    uint8_t out[300];
    reset_test();
    for (unsigned i = 0; i < 37; i++) receive(bytes, sizeof bytes);
    receive(bytes, 4);
    assert(UART4_ReadBuffer(out, sizeof out) == sizeof out);
    assert(UART4_ReadAvailable() == 0);
}

static void test_nonblocking_tx(void) {
    reset_test();
    for (unsigned i = 0; i < 127; i++) assert(UART4_TryWriteByte((uint8_t)i));
    assert(!UART4_TryWriteByte(42));
    uart4_tx_s.tail++;
    assert(UART4_TryWriteByte(42));
}

int main(void) {
    test_raw_reads_and_wrap();
    test_realtime_interception();
    test_delimiter();
    test_snapshot_and_wrapped_delimiter();
    test_overflow_and_errors();
    test_large_buffer_read();
    test_nonblocking_tx();
    puts("UART4 tests passed");
    return 0;
}
