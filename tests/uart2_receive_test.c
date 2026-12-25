#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../srcs/peripheral/uart2.c"

test_uart_status U2STAbits;
test_ipc36 IPC36bits;
uint32_t U2MODECLR, U2STASET, U2STACLR, U2BRG, U2MODE;
uint32_t IEC4, IEC4CLR, IEC4SET, IFS4CLR, IFS4SET, U2MODESET, U2TXREG;

static uint8_t fifo[UART_RXFIFO_DEPTH];
static unsigned fifo_pos, fifo_len;

uint8_t test_uart_read(void) {
    uint8_t byte = fifo[fifo_pos++];
    U2STAbits.URXDA = fifo_pos < fifo_len;
    return byte;
}

static void receive(const uint8_t *data, unsigned len) {
    assert(len <= sizeof fifo);
    memcpy(fifo, data, len);
    fifo_pos = 0;
    fifo_len = len;
    U2STAbits.URXDA = len != 0;
    UART2_RX_InterruptHandler();
}

static void reset_test(void) {
    uart2_rx_s.head = uart2_rx_s.tail = 0;
    uart2_tx_s.head = uart2_tx_s.tail = 0;
    uart2_rx_errors = 0;
    uart2_realtime = 0;
    memset(&U2STAbits, 0, sizeof U2STAbits);
    IEC4 = IEC4CLR = IEC4SET = U2STACLR = 0;
}

// Read byte and buffer snapshots correctly across the RX ring boundary.
static void test_raw_reads_and_wrap(void) {
    uint8_t chunk[8], out[8];
    reset_test();
    assert(UART2_ReadAvailable() == 0);
    assert(UART2_ReadFree() == UART2_RX_BUFFER_SIZE - 1);
    assert(UART2_ReadByte() == -1);
    uart2_rx_s.head = uart2_rx_s.tail = UART2_RX_BUFFER_SIZE - 4U;
    for (unsigned start = 0; start < 256; start += 8) {
        for (unsigned i = 0; i < 8; i++) {
            chunk[i] = (uint8_t)(start + i);
            if (chunk[i] == CMD_STATUS_REPORT || chunk[i] == CMD_CYCLE_START ||
                chunk[i] == CMD_FEED_HOLD || chunk[i] == CMD_RESET)
                chunk[i] = 'A';
        }
        receive(chunk, 8);
        assert(UART2_ReadAvailable() == 8);
        assert(UART2_ReadBuffer(out, 3) == 3);
        assert(memcmp(out, chunk, 3) == 0);
        for (unsigned i = 3; i < 8; i++) {
            assert(UART2_ReadByte() == chunk[i]);
        }
    }
    assert(UART2_ReadAvailable() == 0);
    assert(UART2_ReadBuffer(out, sizeof out) == 0);
}

// Realtime bytes bypass the ring, but damaged bytes do not become events.
static void test_realtime_interception(void) {
    const uint8_t bytes[] = { 'G', CMD_STATUS_REPORT, '1', CMD_FEED_HOLD,
                              CMD_CYCLE_START, CMD_RESET, '\n' };
    const uint8_t damaged[] = { CMD_RESET };
    uint8_t out[3];
    reset_test();
    receive(bytes, sizeof bytes);
    assert(UART2_ReadBuffer(out, sizeof out) == sizeof out);
    assert(memcmp(out, "G1\n", sizeof out) == 0);
    IEC4 = _IEC4_U2RXIE_MASK;
    assert(UART2_TakeRealtime() == (EXEC_STATUS_REPORT | EXEC_FEED_HOLD |
                                    EXEC_CYCLE_START | EXEC_RESET));
    assert(IEC4CLR == _IEC4_U2RXIE_MASK);
    assert(IEC4SET == _IEC4_U2RXIE_MASK);
    assert(UART2_TakeRealtime() == 0);

    // Framing errors prevent a damaged reset character from being acted on.
    reset_test();
    U2STAbits.FERR = 1;
    receive(damaged, sizeof damaged);
    assert(UART2_TakeRealtime() == 0);
    assert(UART2_RX_ErrorsGet() == UART2_RX_ERROR_FRAMING);

    // A valid reset is still intercepted when the RX ring is full.
    reset_test();
    uart2_rx_s.head = UART2_RX_BUFFER_SIZE - 1U;
    receive(bytes + 5, 1);
    assert(UART2_TakeRealtime() == EXEC_RESET);
    assert(UART2_RX_ErrorsGet() == 0);
}

// Delimiter searches include NUL and do not consume data.
static void test_delimiter(void) {
    const uint8_t bytes[] = { 'a', 0, 'b' };
    const uint8_t nul = 0, absent = '\n';
    reset_test();
    receive(bytes, sizeof bytes);
    assert(UART2_ReadAvailableUntil(NULL) == 3);
    assert(UART2_ReadAvailableUntil(&nul) == 1);
    assert(UART2_ReadAvailableUntil(&absent) == -1);
    assert(UART2_ReadByte() == 'a');
    assert(UART2_ReadAvailableUntil(&nul) == 0);
    assert(UART2_ReadByte() == 0);
}

// A read uses its earlier snapshot even when a wrapped delimiter arrives later.
static void test_snapshot_and_wrapped_delimiter(void) {
    const uint8_t bytes[] = { 'x', 'y' };
    const uint8_t newline = '\n';
    uint8_t out[2];
    reset_test();
    uart2_rx_s.head = uart2_rx_s.tail = UART2_RX_BUFFER_SIZE - 1U;
    receive(bytes, sizeof bytes);
    int available = UART2_ReadAvailable();
    receive(&newline, 1);
    assert(UART2_ReadAvailableUntil(&newline) == 2);
    assert(UART2_ReadBuffer(out, (uint16_t)available) == 2);
    assert(memcmp(out, bytes, 2) == 0);
    assert(UART2_ReadByte() == '\n');
}

// Overflow flags remain sticky until acknowledged and can be set again.
static void test_overflow_and_errors(void) {
    uint8_t bytes[8] = {0};
    reset_test();
    for (unsigned i = 0; i < (UART2_RX_BUFFER_SIZE - 1U) / 8U; i++) receive(bytes, 8);
    receive(bytes, 7);
    assert(UART2_ReadAvailable() == UART2_RX_BUFFER_SIZE - 1);
    assert(UART2_ReadFree() == 0);
    receive(bytes, 1);
    assert(UART2_ReadAvailable() == UART2_RX_BUFFER_SIZE - 1);
    assert(UART2_RX_Overflowed());
    receive(bytes, 1);
    assert(UART2_RX_ErrorsGet() == UART2_RX_ERROR_SOFTWARE_OVERFLOW);
    IEC4 = _IEC4_U2RXIE_MASK;
    assert(UART2_RX_ErrorsGetAndClear() == UART2_RX_ERROR_SOFTWARE_OVERFLOW);
    assert(IEC4CLR == _IEC4_U2RXIE_MASK);
    assert(IEC4SET == _IEC4_U2RXIE_MASK);
    assert(UART2_RX_ErrorsGet() == 0);
    receive(bytes, 1);
    assert(UART2_RX_ErrorsGet() == UART2_RX_ERROR_SOFTWARE_OVERFLOW);

    // Hardware overrun, framing, and parity errors are recorded together.
    reset_test();
    U2STAbits.OERR = 1;
    U2STAbits.FERR = 1;
    U2STAbits.PERR = 1;
    receive(bytes, 3);
    assert(UART2_ReadAvailable() == 3);
    assert(U2STACLR == _U2STA_OERR_MASK);
    assert(UART2_RX_ErrorsGet() == (UART2_RX_ERROR_HARDWARE_OVERRUN |
           UART2_RX_ERROR_FRAMING | UART2_RX_ERROR_PARITY));
    assert(UART2_RX_ErrorsGetAndClear() != 0);
    assert(IEC4SET == 0);
}

// Reads larger than 255 bytes retain the full length.
static void test_large_buffer_read(void) {
    uint8_t bytes[8] = {0};
    uint8_t out[300];
    reset_test();
    for (unsigned i = 0; i < 37; i++) receive(bytes, sizeof bytes);
    receive(bytes, 4);
    assert(UART2_ReadBuffer(out, sizeof out) == sizeof out);
    assert(UART2_ReadAvailable() == 0);
}

// Nonblocking TX rejects a full ring and accepts data after space is freed.
static void test_nonblocking_tx(void) {
    reset_test();
    for (unsigned i = 0; i < 127; i++) assert(UART2_TryWriteByte((uint8_t)i));
    assert(!UART2_TryWriteByte(42));
    uart2_tx_s.tail++;
    assert(UART2_TryWriteByte(42));
}

int main(void) {
    test_raw_reads_and_wrap();
    test_realtime_interception();
    test_delimiter();
    test_snapshot_and_wrapped_delimiter();
    test_overflow_and_errors();
    test_large_buffer_read();
    test_nonblocking_tx();
    puts("UART2 tests passed");
    return 0;
}
