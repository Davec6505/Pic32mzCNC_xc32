#include "gcode_parser.h"
#include "motion/planner.h"
#include "motion/stepper.h"
#include "peripheral/ocr.h"
#include "settings_nvm_mock.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

CNC_RuntimeState cnc_runtime;
clk global_clk;
uint32_t IEC0SET, IEC1SET, IEC0CLR, IEC1CLR, IFS0, IFS1, IFS0CLR, IFS1CLR;
test_ipc3 IPC3bits;
test_ipc4 IPC4bits;
test_ipc6 IPC6bits;
test_ipc8 IPC8bits;
uint32_t OC2CON, OC3CON, OC5CON, OC6CON, OC7CON, OC8CON;
uint32_t T2CON, T3CON, T4CON, T5CON, T6CON, T7CON;
uint32_t TMR2, TMR3, TMR4, TMR5, TMR6, TMR7;
uint32_t PR2, PR3, PR4, PR5, PR6, PR7;
uint32_t T2CONSET, T2CONCLR, T4CONSET, T4CONCLR;
uint32_t T5CONSET, T5CONCLR, T6CONSET, T6CONCLR;
uint32_t OC2R, OC2RS, OC3R, OC3RS, OC5R, OC5RS, OC7R, OC7RS;
uint32_t LATASET, LATACLR, LATESET, LATECLR, LATGSET, LATGCLR;

static void finish_x_step(void)
{
    TMR2 = OC5RS;
    IFS0 = _IFS0_OC2IF_MASK;
    STEPPER_InterruptHandler(AXIS_X);
}

static uint8_t input[1024];
static size_t input_head, input_tail;
static char output[8192];
static size_t output_length;
static uint8_t realtime;

int UART2_ReadAvailable(void) { return (int)(input_head - input_tail); }
uint16_t UART2_ReadFree(void) { return 1023U; }
int16_t UART2_ReadByte(void)
{
    return input_head == input_tail ? -1 : input[input_tail++];
}
uint8_t UART2_RX_ErrorsGet(void) { return 0U; }
uint8_t UART2_RX_ErrorsGetAndClear(void) { return 0U; }
uint8_t UART2_TakeRealtime(void)
{
    uint8_t value = realtime;
    realtime = 0U;
    return value;
}
bool UART2_TryWriteByte(uint8_t byte)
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
        else if (ch == CMD_FEED_HOLD) bit_true(realtime, EXEC_FEED_HOLD);
        else if (ch == CMD_CYCLE_START) bit_true(realtime, EXEC_CYCLE_START);
        else if (ch == CMD_RESET) bit_true(realtime, EXEC_RESET);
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
        (void)GCODE_ServiceDirectMotion();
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
    OCR_Initialize();
    GCODE_Initialize();
    assert(GCODE_SynchronizePlanner());
    service(10U);
    assert(strcmp(output, GRBL_BANNER) == 0);
    clear_output();

    feed("G1 X20 Y10 F600\n");
    service(100U);
    assert(cnc_runtime.state == STATE_CYCLE);
    assert(strcmp(output, GRBL_OK) == 0);
    for (unsigned int i = 0; i < 100U; i++)
        finish_x_step();
    assert(cnc_runtime.position_steps[AXIS_X] == 100);
    assert(cnc_runtime.position_steps[AXIS_Y] == 50);

    clear_output();
    feed("?");
    service(10U);
    assert(strstr(output, "<Run|") != NULL);
    assert(strstr(output, "ok\r\n") == NULL);

    feed("!");
    service(3U);
    for (unsigned int i = 0; i < 100U && cnc_runtime.state == STATE_CYCLE; i++)
        finish_x_step();
    assert(cnc_runtime.state == STATE_HOLD);
    feed("~");
    service(3U);
    assert(cnc_runtime.state == STATE_CYCLE);
    for (unsigned int i = 0; i < 1600U && cnc_runtime.state == STATE_CYCLE; i++)
        finish_x_step();
    assert(cnc_runtime.state == STATE_IDLE);
    assert(cnc_runtime.position_steps[AXIS_X] == 1600);
    assert(cnc_runtime.position_steps[AXIS_Y] == 800);

    clear_output();
    feed("G1 X21 F600\n");
    service(100U);
    assert(cnc_runtime.state == STATE_CYCLE);
    cnc_runtime.position_referenced = true;
    feed("\x18");
    service(20U);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!cnc_runtime.position_referenced);
    assert(strstr(output, "ALARM:3\r\n") != NULL);

    puts("Direct motion protocol tests passed");
    return 0;
}
