#include "gcode_parser.h"
#include "motion/planner.h"
#include "settings_nvm_mock.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

CNC_RuntimeState cnc_runtime;
static uint8_t input[1024];
static size_t input_head, input_tail;
static char output[8192];
static size_t output_length;
static uint8_t realtime;

int UART4_ReadAvailable(void) { return (int)(input_head - input_tail); }
uint16_t UART4_ReadFree(void) { return 1023U; }
int16_t UART4_ReadByte(void)
{
    return input_head == input_tail ? -1 : input[input_tail++];
}
uint8_t UART4_RX_ErrorsGet(void) { return 0U; }
uint8_t UART4_RX_ErrorsGetAndClear(void) { return 0U; }
uint8_t UART4_TakeRealtime(void)
{
    uint8_t value = realtime;
    realtime = 0U;
    return value;
}
bool UART4_TryWriteByte(uint8_t byte)
{
    assert(output_length + 1U < sizeof(output));
    output[output_length++] = (char)byte;
    output[output_length] = '\0';
    return true;
}

static void feed(const char* line)
{
    while (*line != '\0') {
        char ch = *line++;
        if (ch == CMD_STATUS_REPORT) bit_true(realtime, EXEC_STATUS_REPORT);
        else {
            assert(input_head < sizeof(input));
            input[input_head++] = (uint8_t)ch;
        }
    }
}

static void service(unsigned int count)
{
    while (count-- != 0U) {
        GCODE_Tasks(100000.0);
        (void)GCODE_RejectUnavailableMotion();
    }
}

static void clear_output(void)
{
    output_length = 0U;
    output[0] = '\0';
}

int main(void)
{
    NVM_MockReset();
    GCODE_Initialize();
    assert(GCODE_SynchronizePlanner());
    service(10U);
    assert(strcmp(output, GRBL_BANNER) == 0);
    clear_output();

    feed("G1 X20 Y10 F600\n");
    service(100U);
    assert(strcmp(output, GRBL_ERROR_UNSUPPORTED) == 0);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);
    assert(cnc_runtime.position_steps[AXIS_Y] == 0);

    clear_output();
    feed("G90\n");
    service(100U);
    assert(strcmp(output, GRBL_OK) == 0);

    clear_output();
    feed("$C\nG1 X20 F600\n");
    service(200U);
    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_OK) == 0);
    assert(cnc_runtime.state == STATE_CHECK_MODE);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);

    clear_output();
    cnc_runtime.state = STATE_ALARM;
    cnc_runtime.alarm_flags = 0U;
    SETTINGS_GetCurrent()->homing_enable = bit(AXIS_X);
    feed("$H\n");
    service(100U);
    assert(strcmp(output, GRBL_ERROR_UNSUPPORTED) == 0);
    assert(cnc_runtime.state == STATE_ALARM);

    puts("Motion unavailable protocol tests passed");
    return 0;
}
