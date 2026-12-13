#include "gcode_parser.h"
#include "uart4.h"
#include "uart_utils.h"
#include "settings_nvm_mock.h"
#include "planner.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static const char banner[] =
    "Grbl 1.1h ['$' for help]\r\n[MSG:Motion unavailable]\r\n";
static const char banner_defaults[] =
    "Grbl 1.1h ['$' for help]\r\n[MSG:Motion unavailable]\r\n"
    "[MSG:Settings defaults loaded; flash empty or invalid]\r\n";
static const char info[] =
    "[VER:Pic32mzCNC:motion-disabled]\r\n[OPT:,0,1023]\r\nok\r\n";
static const char parser_state[] =
    "[GC:G0 G54 G17 G21 G90 G94 M5 M9 T0 F0.000 S0.000]\r\nok\r\n";
static const char idle_status[] =
    "<Idle|MPos:0.000,0.000,0.000,0.000|WCO:0.000,0.000,0.000,0.000|Bf:64,1023>\r\n";
static const char alarm_status[] =
    "<Alarm|MPos:0.000,0.000,0.000,0.000|WCO:0.000,0.000,0.000,0.000|Bf:64,1023>\r\n";
CNC_RuntimeState cnc_runtime;
static uint8_t planner_used;
static uint8_t input[4096];
static size_t input_head, input_tail;
static char output[16384];
static size_t output_length, allowance;
static uint8_t errors;
static bool error_during_read;

int UART4_ReadAvailable(void) { return (int)(input_head - input_tail); }
uint16_t UART4_ReadFree(void) { return 1023U; }
uint8_t planner_buffer_count(void) { return planner_used; }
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
    memset(&cnc_runtime, 0, sizeof(cnc_runtime));
    planner_used = 0;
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
    feed("$G\nG0X1\n");
    run(100);
    snprintf(expected, sizeof(expected), "%serror:20\r\n", parser_state);
    assert(strcmp(output, expected) == 0);

    start();
    allowance = 0;
    uint8_t full_parser_queue[UART_OUTPUT_BUFFER_SIZE];
    memset(full_parser_queue, 'x', sizeof(full_parser_queue));
    assert(UART_Write(full_parser_queue, sizeof(full_parser_queue)));
    feed("$G\nG0X1\n");
    run(50);
    assert(UART4_ReadAvailable() == 5);
    allowance = sizeof(output) - 1U;
    run(300);
    assert(memcmp(output, full_parser_queue, sizeof(full_parser_queue)) == 0);
    snprintf(expected, sizeof(expected), "%serror:20\r\n", parser_state);
    assert(strcmp(output + sizeof(full_parser_queue), expected) == 0);

    start();
    feed("$12=0.015\n$$\n");
    run(100);
    assert(strstr(output, "ok\r\n$0=") == output);
    assert(strstr(output, "$12=0.015\r\n") != NULL);
    output_length = 0;
    output[0] = '\0';
    GCODE_Initialize();
    run(20);
    assert(strcmp(output, banner) == 0);
    output_length = 0;
    output[0] = '\0';
    feed("$$\n");
    run(100);
    assert(strstr(output, "$12=0.015\r\n") != NULL);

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
    snprintf(expected, sizeof(expected), "%serror:20\r\n", idle_status);
    assert(strcmp(output, expected) == 0);

    start();
    cnc_runtime.position_steps[0] = 800;
    cnc_runtime.position_steps[1] = -160;
    cnc_runtime.position_steps[2] = 3200;
    cnc_runtime.position_steps[3] = 80;
    assert(SETTINGS_SetWorkCoordinateSystem(0, 3.0f, 2.0f, -1.0f, 0.5f));
    SETTINGS_SetG92Offset(1.0f, -1.0f, 0.5f, 0.5f);
    planner_used = 2;
    feed("?");
    run(20);
    assert(strcmp(output, "<Idle|MPos:10.000,-2.000,1.000,1.000|"
                          "WCO:4.000,1.000,-0.500,1.000|Bf:62,1023>\r\n") == 0);
    output_length = 0;
    output[0] = '\0';
    SETTINGS_GetCurrent()->status_report_mask = 0;
    feed("?");
    run(20);
    assert(strcmp(output, "<Idle|WPos:6.000,-3.000,1.500,0.000|"
                          "WCO:4.000,1.000,-0.500,1.000>\r\n") == 0);
    output_length = 0;
    output[0] = '\0';
    SETTINGS_GetCurrent()->report_inches = 1;
    feed("?");
    run(20);
#if A_AXIS_ROTARY
    assert(strcmp(output, "<Idle|WPos:0.2362,-0.1181,0.0591,0.0000|"
                          "WCO:0.1575,0.0394,-0.0197,1.0000>\r\n") == 0);
#else
    assert(strcmp(output, "<Idle|WPos:0.2362,-0.1181,0.0591,0.0000|"
                          "WCO:0.1575,0.0394,-0.0197,0.0394>\r\n") == 0);
#endif

    start();
    SETTINGS_GetCurrent()->steps_per_mm[0] = 0.0f;
    feed("?");
    run(20);
    assert(strcmp(output, "[MSG:Status report failed]\r\n") == 0);

    start();
    allowance = 0;
    uint8_t full_status_queue[UART_OUTPUT_BUFFER_SIZE];
    memset(full_status_queue, 'x', sizeof(full_status_queue));
    assert(UART_Write(full_status_queue, sizeof(full_status_queue)));
    feed("?G0X1\n");
    run(50);
    assert(UART4_ReadAvailable() == 5);
    allowance = sizeof(output) - 1U;
    run(300);
    assert(memcmp(output, full_status_queue, sizeof(full_status_queue)) == 0);
    snprintf(expected, sizeof(expected), "%serror:20\r\n", idle_status);
    assert(strcmp(output + sizeof(full_status_queue), expected) == 0);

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
    snprintf(expected, sizeof(expected), "[MSG:RX error; reset required]\r\n"
             "%sok\r\nerror:9\r\n", alarm_status);
    assert(strcmp(output, expected) == 0);
    feed("\x18");
    run(30);
    assert(!GCODE_HasAlarm());
    assert(strcmp(output + strlen(expected), banner) == 0);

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
