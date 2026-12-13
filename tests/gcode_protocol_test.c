#include "gcode_parser.h"
#include "uart4.h"
#include "uart_utils.h"
#include "settings_nvm_mock.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static const char banner[] =
    "Grbl 1.1h ['$' for help]\r\n[MSG:Motion unavailable]\r\n";
static const char banner_defaults[] =
    "Grbl 1.1h ['$' for help]\r\n[MSG:Motion unavailable]\r\n"
    "[MSG:Settings defaults loaded; flash empty or invalid]\r\n";
static const char info[] =
    "[VER:Pic32mzCNC:motion-disabled]\r\n[OPT:,0,1023]\r\nok\r\n";
static uint8_t input[4096];
static size_t input_head, input_tail;
static char output[16384];
static size_t output_length, allowance;
static uint8_t errors;
static bool error_during_read;

int UART4_ReadAvailable(void) { return (int)(input_head - input_tail); }
int16_t UART4_ReadByte(void)
{
    if (input_head == input_tail) return -1;
    uint8_t result = input[input_tail++];
    if (error_during_read) {
        errors = UART4_RX_ERROR_FRAMING;
        error_during_read = false;
    }
    return result;
}
uint8_t UART4_RX_ErrorsGet(void) { return errors; }
uint8_t UART4_RX_ErrorsGetAndClear(void)
{
    uint8_t result = errors;
    errors = 0;
    error_during_read = false;
    return result;
}
bool UART4_TryWriteByte(uint8_t byte)
{
    if (allowance == 0) return false;
    assert(output_length < sizeof(output) - 1U);
    output[output_length++] = (char)byte;
    output[output_length] = '\0';
    allowance--;
    return true;
}
static void feed(const char* text)
{
    size_t length = strlen(text);
    assert(input_head + length <= sizeof(input));
    memcpy(input + input_head, text, length);
    input_head += length;
}
static void run(size_t cycles)
{
    while (cycles-- != 0) GCODE_Tasks();
}
static void start(void)
{
    input_head = input_tail = output_length = 0;
    output[0] = '\0';
    allowance = sizeof(output) - 1U;
    errors = 0;
    NVM_MockReset();
    GCODE_Initialize();
    run(10);
    assert(strcmp(output, banner_defaults) == 0);
    output_length = 0;
    output[0] = '\0';
}

int main(void)
{
    start();
    feed("$i\r\n (note)\nG0X1\n$\n");
    run(300);
    char expected[512];
    snprintf(expected, sizeof(expected), "%sok\r\nerror:20\r\n"
             "[HLP:$$ $n=value $I]\r\nok\r\n", info);
    assert(strcmp(output, expected) == 0);

    start();
    feed("$100=123\n$100=0\n$210=99\n$100=NAN\n$100=5BAD\n");
    run(200);
    assert(strcmp(output, "ok\r\nerror:3\r\nerror:3\r\nerror:3\r\nerror:3\r\n") == 0);
    assert(NVM_MockEraseCount() == 1);
    output_length = 0;
    output[0] = '\0';
    feed("$$\n");
    run(100);
    assert(strstr(output, "$100=123.000\r\n") != NULL);
    output_length = 0;
    output[0] = '\0';
    GCODE_Initialize();
    run(20);
    assert(strcmp(output, banner) == 0);
    output_length = 0;
    output[0] = '\0';
    feed("$$\n");
    run(100);
    assert(strstr(output, "$100=123.000\r\n") != NULL);

    start();
    NVM_MockFailErase(true);
    feed("$100=99\n$$\n");
    run(100);
    assert(strstr(output, "[MSG:Settings save failed]\r\nerror:20\r\n") == output);
    assert(strstr(output, "$100=80.000\r\n") != NULL);

    start();
    feed("G0?X1\n");
    run(100);
    assert(strcmp(output, "<Idle>\r\nerror:20\r\n") == 0);

    start();
    char long_line[100];
    memset(long_line, 'A', sizeof(long_line));
    long_line[sizeof(long_line) - 2U] = '\n';
    long_line[sizeof(long_line) - 1U] = '\0';
    feed(long_line);
    run(300);
    assert(strcmp(output, "error:11\r\n") == 0);

    start();
    feed("$100=99\n");
    run(7);
    error_during_read = true;
    run(40);
    assert(NVM_MockEraseCount() == 0);
    assert(GCODE_HasAlarm());
    assert(strcmp(output, "[MSG:RX error; reset required]\r\n") == 0);

    start();
    allowance = 0;
    uint8_t full_settings_queue[UART_OUTPUT_BUFFER_SIZE];
    memset(full_settings_queue, 'x', sizeof(full_settings_queue));
    assert(UART_Write(full_settings_queue, sizeof(full_settings_queue)));
    feed("$$\nG0X1\n");
    run(50);
    assert(UART4_ReadAvailable() == 5);
    allowance = sizeof(output) - 1U;
    run(300);
    assert(memcmp(output, full_settings_queue, sizeof(full_settings_queue)) == 0);
    assert(strstr(output + sizeof(full_settings_queue), "$100=80.000\r\n") != NULL);
    assert(strstr(output + sizeof(full_settings_queue), "error:20\r\n") != NULL);

    start();
    feed("$I\n");
    run(3);
    errors = UART4_RX_ERROR_SOFTWARE_OVERFLOW;
    run(30);
    assert(strcmp(output, "[MSG:RX error; reset required]\r\n") == 0);
    assert(GCODE_HasAlarm());

    start();
    feed("G0X1");
    run(20);
    errors = UART4_RX_ERROR_FRAMING;
    feed("0\n");
    run(30);
    assert(GCODE_HasAlarm());
    feed("?\nG0X1\n");
    run(100);
    assert(strcmp(output, "[MSG:RX error; reset required]\r\n"
                  "<Alarm>\r\nok\r\nerror:9\r\n") == 0);
    feed("\x18");
    run(30);
    assert(!GCODE_HasAlarm());
    assert(strcmp(output + strlen("[MSG:RX error; reset required]\r\n"
                                  "<Alarm>\r\nok\r\nerror:9\r\n"), banner) == 0);

    start();
    allowance = 0;
    uint8_t full[UART_OUTPUT_BUFFER_SIZE];
    memset(full, 'x', sizeof(full));
    assert(UART_Write(full, sizeof(full)));
    feed("$I\nG0X1\n");
    run(50);
    assert(UART4_ReadAvailable() == 5);
    allowance = sizeof(output) - 1U;
    run(300);
    assert(output_length == sizeof(full) + strlen(info) + strlen("error:20\r\n"));
    assert(memcmp(output, full, sizeof(full)) == 0);
    assert(memcmp(output + sizeof(full), info, strlen(info)) == 0);
    assert(strcmp(output + sizeof(full) + strlen(info), "error:20\r\n") == 0);

    input_head = input_tail = output_length = 0;
    output[0] = '\0';
    allowance = 3;
    NVM_MockReset();
    GCODE_Initialize();
    run(10);
    feed("\x18");
    run(10);
    allowance = sizeof(output) - 1U;
    run(100);
    snprintf(expected, sizeof(expected), "%s%s", banner_defaults, banner);
    assert(strcmp(output, expected) == 0);
    puts("G-code protocol tests passed");
    return 0;
}
