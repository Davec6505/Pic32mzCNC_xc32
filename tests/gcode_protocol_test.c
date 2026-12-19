#include "gcode_parser.h"
#include "uart4.h"
#include "uart_utils.h"
#include "settings_nvm_mock.h"
#include "planner.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define TEST_UPDATE_FREQUENCY_HZ 100000.0

static const char banner[] = GRBL_BANNER;
#ifndef GCODE_MOTION_HANDOFF_TEST
static const char info[] = GRBL_BUILD_INFO;
#endif
static const char parser_state[] =
    "[GC:G0 G54 G17 G21 G90 G94 M5 M9 T0 F0.000 S0.000]\r\nok\r\n";
#ifndef GCODE_MOTION_HANDOFF_TEST
static const char idle_status[] =
    "<Idle|MPos:0.000,0.000,0.000,0.000|WCO:0.000,0.000,0.000,0.000|Bf:64,1023>\r\n";
static const char alarm_status[] =
    "<Alarm|MPos:0.000,0.000,0.000,0.000|WCO:0.000,0.000,0.000,0.000|Bf:64,1023>\r\n";
#endif
CNC_RuntimeState cnc_runtime;

#ifndef GCODE_REAL_PLANNER_TEST
static uint8_t planner_used;
static float planner_initial_position[AXIS_COUNT];
static bool planner_init_result = true;
static unsigned int planner_init_calls;
#endif

static uint8_t input[4096];
static size_t input_head, input_tail;
static char output[16384];
static size_t output_length, allowance;
static uint8_t errors;
static uint8_t realtime;
static bool error_during_read;

#ifdef GCODE_MOTION_HANDOFF_TEST
#ifndef GCODE_REAL_PLANNER_TEST
static planner_result_t mock_planner_result;
static unsigned int mock_planner_calls;
   static double mock_update_frequency;
#endif
#endif

int UART4_ReadAvailable(void) { return (int)(input_head - input_tail); }
uint16_t UART4_ReadFree(void) { return 1023U; }

#ifndef GCODE_REAL_PLANNER_TEST
uint8_t planner_buffer_count(void) { return planner_used; }

bool planner_buffer_init(const float position[AXIS_COUNT])
{
    if (position == NULL)
    return false;
    memcpy(planner_initial_position, position, sizeof(planner_initial_position));
    planner_init_calls++;
    return planner_init_result;
}

#endif

#ifdef GCODE_MOTION_HANDOFF_TEST
#ifndef GCODE_REAL_PLANNER_TEST
planner_result_t planner_create_plan(const gcode_motion_block* block,
                                     motion_plan_segment_t* plan,
                                     double update_frequency)
{
    mock_update_frequency = update_frequency;
    assert(block != NULL);
    assert(plan != NULL);
    assert(update_frequency > 0.0);
    mock_planner_calls++;
    if (mock_planner_result == PLANNER_RESULT_PLANNED)
        planner_used++;
    return mock_planner_result;
}
#endif

// shared function to service pending motion from actual code
static void service_pending_motion(void)
{
     
    bool serviced = GCODE_ServicePendingMotion(100000.0);
    assert(serviced);
    
}
#endif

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
uint8_t UART4_TakeRealtime(void)
{
    uint8_t result = realtime;
    realtime = 0;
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
    while (*text != '\0') {
        uint8_t byte = (uint8_t)*text++;
        switch (byte) {
            case CMD_STATUS_REPORT: bit_true(realtime, EXEC_STATUS_REPORT); break;
            case CMD_CYCLE_START: bit_true(realtime, EXEC_CYCLE_START); break;
            case CMD_FEED_HOLD: bit_true(realtime, EXEC_FEED_HOLD); break;
            case CMD_RESET: bit_true(realtime, EXEC_RESET); break;
            default:
                assert(input_head < sizeof(input));
                input[input_head++] = byte;
                break;
        }
    }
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
    realtime = 0;
#ifndef GCODE_REAL_PLANNER_TEST
    planner_used = 0;
#ifdef GCODE_MOTION_HANDOFF_TEST
    mock_planner_result = PLANNER_RESULT_UNSUPPORTED_MOTION;
    mock_planner_calls = 0U;
#endif
#endif
    memset(&cnc_runtime, 0, sizeof(cnc_runtime));
    NVM_MockReset();
    GCODE_Initialize();
    run(10);
    assert(strcmp(output, banner) == 0);
    output_length = 0;
    output[0] = '\0';
}

int main(void)
{
#if defined(GCODE_REAL_PLANNER_TEST)
    start();
    assert(GCODE_SynchronizePlanner());

    feed("G0X1\n");
    run(100);

    gcode_motion_block block;
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(block.axis_values[AXIS_X] == 1.0f);
    assert(output_length == 0U);

    service_pending_motion();
    assert(planner_buffer_count() == 1U);

    motion_plan_segment_t* plan;
    assert(planner_buffer_peek(0U, &plan));
    assert(plan->cruise.axis_steps[AXIS_X] == 80);

    run(100);
    assert(strcmp(output, GRBL_OK) == 0);

    feed("$G\n");
    run(100);
    char expected[256];
    snprintf(expected, sizeof(expected), "%s%s", GRBL_OK, parser_state);
    assert(strcmp(output, expected) == 0);

    start();
    assert(GCODE_SynchronizePlanner());

    motion_plan_segment_t dummy = {0};
    for (unsigned int i = 0; i < PLANNER_BUFFER_SIZE; i++)
        assert(planner_buffer_enqueue(&dummy));

    feed("G0X1\n");
    run(100);
    service_pending_motion();
    //full buffer test
    assert(planner_buffer_count() == PLANNER_BUFFER_SIZE);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(output_length == 0U);

    //real time status query test
    feed("?");
    run(100);

    assert(strcmp(output,
        "<Idle|MPos:0.000,0.000,0.000,0.000|WCO:0.000,0.000,0.000,0.000|Bf:0,1023>\r\n") == 0);
    assert(GCODE_CurrentMotionBlock(&block) == 0);

    output_length = 0;
    output[0] = '\0';

    assert(planner_buffer_dequeue(&dummy));
    service_pending_motion();

    assert(planner_buffer_count() == PLANNER_BUFFER_SIZE);
    assert(GCODE_CurrentMotionBlock(&block) == -1);
    assert(planner_buffer_peek(PLANNER_BUFFER_SIZE - 1U, &plan));
    assert(plan->cruise.axis_steps[AXIS_X] == 80);

    run(100);
    assert(strcmp(output, GRBL_OK) == 0);

    //test case - reset while a command is waiting must not be queued
    start();
    assert(GCODE_SynchronizePlanner());

    for (unsigned int i = 0; i < PLANNER_BUFFER_SIZE; i++)
        assert(planner_buffer_enqueue(&dummy));

    feed("G0X1\n");
    run(100);
    service_pending_motion();
    assert(GCODE_CurrentMotionBlock(&block) == 0);

    feed("\x18"); /* GRBL soft reset */
    run(100);

    assert(strcmp(output, banner) == 0);
    assert(planner_buffer_count() == 0U);
    assert(GCODE_CurrentMotionBlock(&block) == -1);

    service_pending_motion();
    run(100);
    assert(strcmp(output, banner) == 0);

    //test planner used the previous queued position not the physical position when planning next move
    start();
    assert(GCODE_SynchronizePlanner());

    feed("G0X1\n");
    run(100);
    service_pending_motion();
    run(100);

    feed("G1X2F100\n");
    run(100);

    assert(strcmp(output, GRBL_OK) == 0);
    assert(GCODE_CurrentMotionBlock(&block) == 0);

    service_pending_motion();
    run(100);

    assert(strcmp(output, GRBL_OK GRBL_OK) == 0);
    assert(planner_buffer_count() == 2U);

    assert(planner_buffer_peek(0U, &plan));
    assert(plan->cruise.axis_steps[AXIS_X] == 80);

    assert(planner_buffer_peek(1U, &plan));
    assert(plan->cruise.axis_steps[AXIS_X] == 80);

    assert(cnc_runtime.position_steps[AXIS_X] == 0);

    //test planner rejection, a rejection must not change the queued position
    start();
    assert(GCODE_SynchronizePlanner());

    feed("G0X1\n");
    run(100);
    service_pending_motion();
    run(100);

    feed("G1X30000000F100\n");
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);

    service_pending_motion();
    run(100);

    assert(strcmp(output, GRBL_OK GRBL_ERROR_INVALID_TARGET) == 0);;
    assert(planner_buffer_count() == 1U);

    feed("$G\n");
    run(100);

    snprintf(expected, sizeof(expected), "%s%s%s",
             GRBL_OK, GRBL_ERROR_INVALID_TARGET, parser_state);
    assert(strcmp(output, expected) == 0);

    feed("G0X2\n");
    run(100);
    service_pending_motion();
    run(100);

    assert(planner_buffer_count() == 2U);
    assert(planner_buffer_peek(1U, &plan));
    assert(plan->cruise.axis_steps[AXIS_X] == 80);

    //test 2 lines arriving before either is acknowledged check ordered responses
        start();
    assert(GCODE_SynchronizePlanner());

    feed("G0X1\nG1X2F100\n");
    run(100);

    assert(output_length == 0U);
    assert(planner_buffer_count() == 0U);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(block.axis_values[AXIS_X] == 1.0f);

    service_pending_motion();
    run(100);

    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_count() == 1U);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(block.axis_values[AXIS_X] == 2.0f);

    service_pending_motion();
    run(100);

    assert(strcmp(output, GRBL_OK GRBL_OK) == 0);
    assert(planner_buffer_count() == 2U);
    assert(GCODE_CurrentMotionBlock(&block) == -1);

    //@ 80 steps per unit x0.006 round to 0 adding another 0.001 reaches 0.007 which round to 1 step
    start();
    assert(GCODE_SynchronizePlanner());

    feed("G0X0.006\n");
    run(100);
    service_pending_motion();
    run(100);

    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_count() == 0U);

    feed("G91X0.001\n");
    run(100);
    service_pending_motion();
    run(100);

    assert(strcmp(output, GRBL_OK GRBL_OK) == 0);
    assert(planner_buffer_count() == 1U);
    assert(planner_buffer_peek(0U, &plan));
    assert(plan->cruise.axis_steps[AXIS_X] == 1);

    start();

    cnc_runtime.position_steps[AXIS_X] = -1600000000;
    assert(GCODE_SynchronizePlanner());

    feed("G0X20000000\n");
    run(100);

    bool handled = GCODE_ServicePendingMotion(TEST_UPDATE_FREQUENCY_HZ);
    run(100);

    assert(handled);
    assert(strcmp(output, GRBL_ERROR_INVALID_TARGET) == 0);
    assert(planner_buffer_count() == 0U);

    start();
    assert(GCODE_SynchronizePlanner());

    SETTINGS_GetCurrent()->steps_per_mm[AXIS_X] = 0.0f;

    feed("G0X1\n");
    run(100);

    handled = GCODE_ServicePendingMotion(TEST_UPDATE_FREQUENCY_HZ);
    run(100);

    assert(!handled);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(planner_buffer_count() == 0U);
    assert(output_length == 0U);

    puts("Real planner handoff test passed");
    return 0;
#elif defined(GCODE_MOTION_HANDOFF_TEST)
    start();

    // test calling coordinator when no command is waiting is safe
    bool idle_service = GCODE_ServicePendingMotion(100000.0);
    assert(idle_service);
    assert(mock_planner_calls == 0U);
    assert(output_length == 0U);

    feed("G0X1\n");
    run(100);
    assert(output_length == 0U);

    gcode_motion_block block;
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(block.modal.motion == G0);
    assert(block.axis_words == bit(AXIS_X));
    assert(block.axis_values[AXIS_X] == 1.0f);

    mock_planner_result = PLANNER_RESULT_FULL;
    // Test invalid update frequencies for GCODE_ServicePendingMotion
    bool serviced = GCODE_ServicePendingMotion(0.0);
    assert(!serviced);

    serviced = GCODE_ServicePendingMotion(-1.0);
    assert(!serviced);

    serviced = GCODE_ServicePendingMotion(NAN);
    assert(!serviced);

    assert(mock_planner_calls == 0U);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(output_length == 0U);

    service_pending_motion();
    assert(mock_planner_calls == 1U);
    assert(output_length == 0U);
    assert(GCODE_CurrentMotionBlock(&block) == 0);

    mock_planner_result = PLANNER_RESULT_PLANNED;
    service_pending_motion();
    assert(mock_planner_calls == 2U);
    assert(GCODE_CurrentMotionBlock(&block) == -1);
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_used == 1U);

    feed("G1X2F100\n");
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(block.modal.motion == G1);
    assert(block.modal.feed_rate == 100.0f);

    mock_planner_result = PLANNER_RESULT_UNSUPPORTED_MOTION;
    service_pending_motion();
    run(100);
    assert(strcmp(output, "ok\r\n" GRBL_ERROR_UNSUPPORTED) == 0);

    feed("$G\n");
    run(100);
    char expected[256];
    snprintf(expected, sizeof(expected), "ok\r\n" GRBL_ERROR_UNSUPPORTED "%s",
             parser_state);
    assert(strcmp(output, expected) == 0);

    //PENDING must leave the command waiting without an OK   
    start();

    feed("G0X1\n");
    run(100);

    mock_planner_result = PLANNER_RESULT_PENDING;
    service_pending_motion();

    assert(mock_planner_calls == 1U);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(output_length == 0U);

    mock_planner_result = PLANNER_RESULT_PLANNED;
    service_pending_motion();
    run(100);

    assert(mock_planner_calls == 2U);
    assert(GCODE_CurrentMotionBlock(&block) == -1);
    assert(strcmp(output, GRBL_OK) == 0);

    // verify coordinate passes it frequency to timer1
    start();
    feed("G0X1\n");
    run(100);

    mock_planner_result = PLANNER_RESULT_FULL;
    serviced = GCODE_ServicePendingMotion(50000.0);

    assert(serviced);
    assert(mock_planner_calls == 1U);
    assert(mock_update_frequency == 50000.0);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(output_length == 0U);

    //test coordinator sends the right response
    start();
    feed("G0X1\n");
    run(100);

    mock_planner_result = PLANNER_RESULT_UNSUPPORTED_MOTION;
    service_pending_motion();
    run(100);

    assert(strcmp(output, GRBL_ERROR_UNSUPPORTED) == 0);

    start();
    feed("G0X1\n");
    run(100);

    mock_planner_result = PLANNER_RESULT_INVALID_FEED;
    service_pending_motion();
    run(100);

    assert(strcmp(output, GRBL_ERROR_NO_FEED) == 0);

    start();
    feed("G0X1\n");
    run(100);

    mock_planner_result = PLANNER_RESULT_ERROR;
    serviced = GCODE_ServicePendingMotion(TEST_UPDATE_FREQUENCY_HZ);
    run(100);

    assert(!serviced);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(output_length == 0U);

    puts("G-code motion handoff tests passed");
    return 0;
#else

    //test size of move.
    start();

    cnc_runtime.position_steps[AXIS_X] = -1600000000;
    feed("$C\nG1X20000000F100\n");
    run(200);
    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_ERROR_INVALID_TARGET) == 0);
    
    feed("$G\nG0X-19900000\n");
    run(200);

    char check_expected[256];
    snprintf(check_expected, sizeof(check_expected), "%s%s%s%s",
            GRBL_MSG_CHECK_ENABLED, GRBL_ERROR_INVALID_TARGET,
            parser_state, GRBL_OK);

    assert(strcmp(output, check_expected) == 0);
    assert(planner_used == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == -1600000000);
    start();
    
    cnc_runtime.position_steps[AXIS_X] = 800;
    cnc_runtime.position_steps[AXIS_Y] = -400;
    cnc_runtime.position_steps[AXIS_Z] = 6400;
    cnc_runtime.position_steps[AXIS_A] = 240;
    
    float position[AXIS_COUNT];
    assert(GCODE_GetMachinePosition(position));
    assert(position[AXIS_X] == 10.0f);
    assert(position[AXIS_Y] == -5.0f);
    assert(position[AXIS_Z] == 2.0f);
    assert(position[AXIS_A] == 3.0f);
    assert(!GCODE_GetMachinePosition(NULL));

        planner_init_calls = 0U;
    planner_init_result = true;

    assert(GCODE_SynchronizePlanner());
    assert(planner_init_calls == 1U);

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        assert(planner_initial_position[axis] == position[axis]);

    planner_init_result = false;
    assert(!GCODE_SynchronizePlanner());
    assert(planner_init_calls == 2U);
    planner_init_result = true;

    SETTINGS_GetCurrent()->steps_per_mm[AXIS_X] = 0.0f;
    assert(!GCODE_GetMachinePosition(position));
    
    assert(!GCODE_SynchronizePlanner());
    assert(planner_init_calls == 2U);
    
    start();


    feed("$i\r\n (note)\nG0X1\n$\n");
    run(300);
    char expected[512];
    snprintf(expected, sizeof(expected), "%sok\r\nerror:20\r\n"
             "[HLP:$$ $n=value $I $C]\r\nok\r\n", info);
    assert(strcmp(output, expected) == 0);

    start();
    feed("$C\n");
    run(20);
    feed("?\n");
    run(50);
    snprintf(expected, sizeof(expected),
             "[MSG:Enabled]\r\nok\r\n"
             "<Check|MPos:0.000,0.000,0.000,0.000|"
             "WCO:0.000,0.000,0.000,0.000|Bf:64,1023>\r\n"
             "ok\r\n");
    assert(strcmp(output, expected) == 0);
    output_length = 0;
    output[0] = '\0';
    feed("$C\n");
    run(20);
    feed("?\n");
    run(50);
    snprintf(expected, sizeof(expected),
             "[MSG:Disabled]\r\nok\r\n"
             "<Idle|MPos:0.000,0.000,0.000,0.000|"
             "WCO:0.000,0.000,0.000,0.000|Bf:64,1023>\r\n"
             "ok\r\n");
    assert(strcmp(output, expected) == 0);

    start();
    feed("$G\nG0X1\n");
    run(100);
    snprintf(expected, sizeof(expected), "%serror:20\r\n", parser_state);
    assert(strcmp(output, expected) == 0);

    start();
    feed("$C\nG1X1\n$G\nG1X1Y2Z.5A3F100\nY4\nG0X-1\n$G\n"
         "G20G1X5F-1\n$G\nG0G1X1\nX1X2\nG1X.\nG2X1\nG1.00000001X1\n1X1\n");
    run(1200);
    feed("?\n$C\n$G\n");
    run(200);
    snprintf(expected, sizeof(expected),
             "[MSG:Enabled]\r\nok\r\nerror:22\r\n%s"
             "ok\r\nok\r\nok\r\n"
             "[GC:G0 G54 G17 G21 G90 G94 M5 M9 T0 F100.000 S0.000]\r\nok\r\n"
             "error:4\r\n"
             "[GC:G0 G54 G17 G21 G90 G94 M5 M9 T0 F100.000 S0.000]\r\nok\r\n"
             "error:21\r\nerror:25\r\nerror:2\r\nerror:20\r\nerror:20\r\nerror:1\r\n"
             "<Check|MPos:0.000,0.000,0.000,0.000|"
             "WCO:0.000,0.000,0.000,0.000|Bf:64,1023>\r\n"
             "ok\r\n[MSG:Disabled]\r\nok\r\n%s", parser_state, parser_state);
    assert(strcmp(output, expected) == 0);
    assert(planner_used == 0U);
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        assert(cnc_runtime.position_steps[axis] == 0);

    start();
    feed("$C\nG91G0X10000000\nX10000000\nX10000000\n"
         "X-10000000\nX10000000\nG90G20X1100000\nG21X1100000\n$G\n");
    run(600);
    assert(strcmp(output,
        "[MSG:Enabled]\r\nok\r\nok\r\nok\r\nerror:33\r\n"
        "ok\r\nok\r\nerror:33\r\nok\r\n"
        "[GC:G0 G54 G17 G21 G91 G94 M5 M9 T0 F0.000 S0.000]\r\nok\r\n") == 0);
    assert(planner_used == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);

    start();
    cnc_runtime.position_steps[AXIS_X] = 800;
    assert(SETTINGS_SetWorkCoordinateSystem(0, 10000000.0f, 0, 0, 0));
    feed("$C\nG0X20000000\nG91X20000000\nG90X-10000000\n"
         "G91X20000000\nX10000000\nG20G1A1F10\n$G\n");
    run(600);
    assert(strcmp(output,
        "[MSG:Enabled]\r\nok\r\nerror:33\r\nok\r\nok\r\nok\r\n"
        "error:33\r\nok\r\n"
        "[GC:G1 G54 G17 G20 G91 G94 M5 M9 T0 F254.000 S0.000]\r\nok\r\n") == 0);
    assert(planner_used == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 800);
    assert(cnc_runtime.position_steps[AXIS_A] == 0);
    output_length = 0;
    output[0] = '\0';
    SETTINGS_GetCurrent()->report_inches = 1;
    feed("$G\nF0\nG90\nX1\nG1\n");
    run(200);
    assert(strcmp(output,
        "[GC:G1 G54 G17 G20 G91 G94 M5 M9 T0 F10.000 S0.000]\r\nok\r\n"
        "ok\r\nok\r\nerror:22\r\nerror:22\r\n") == 0);

    start();
    allowance = 0;
    uint8_t full_parser_queue[UART_OUTPUT_BUFFER_SIZE];
    memset(full_parser_queue, 'x', sizeof(full_parser_queue));
    assert(UART_Write(full_parser_queue, sizeof(full_parser_queue)));
    feed("$G\nG0X1\n");
    run(50);
    assert(UART4_ReadAvailable() == 0);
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
    assert(UART4_ReadAvailable() == 0);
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
    assert(UART4_ReadAvailable() == 0);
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
    assert(UART4_ReadAvailable() == 0);
    allowance = sizeof(output) - 1U;
    run(300);
    assert(output_length == sizeof(full) + strlen(info) + strlen("error:20\r\n"));
    assert(memcmp(output, full, sizeof(full)) == 0);
    assert(memcmp(output + sizeof(full), info, strlen(info)) == 0);
    assert(strcmp(output + sizeof(full) + strlen(info), "error:20\r\n") == 0);

    start();
    allowance = 0;
    assert(UART_Write(full, sizeof(full)));
    feed("$I\n$C\nG0X1\n$C\nG0X2\n$C\nG0X3\n"
         "$C\nG0X4\n$C\nG0X5\n$C\nG0X6\n");
    run(300);
    assert(UART4_ReadAvailable() > 0);
    assert(cnc_runtime.state == STATE_IDLE);
    allowance = sizeof(output) - 1U;
    run(500);
    const char* command_group = "[MSG:Enabled]\r\nok\r\nok\r\n"
                                "[MSG:Disabled]\r\nok\r\nerror:20\r\n";
    snprintf(expected, sizeof(expected), "%s%s%s%s",
             info, command_group, command_group, command_group);
    assert(memcmp(output, full, sizeof(full)) == 0);
    assert(strcmp(output + sizeof(full), expected) == 0);
    assert(UART4_ReadAvailable() == 0);
    assert(cnc_runtime.state == STATE_IDLE);

    start();
    feed("$C\n");
    run(20);
    assert(cnc_runtime.state == STATE_CHECK_MODE);
    output_length = 0;
    output[0] = '\0';
    allowance = 0;
    memset(full, 'x', sizeof(full));
    assert(UART_Write(full, sizeof(full)));
    feed("$I\n$C\n$100=99\n");
    run(50);
    assert(UART4_ReadAvailable() == 0);
    assert(NVM_MockEraseCount() == 0);
    feed("\x18");
    run(20);
    assert(cnc_runtime.state == STATE_IDLE);
    allowance = sizeof(output) - 1U;
    run(100);
    assert(memcmp(output, full, sizeof(full)) == 0);
    assert(strcmp(output + sizeof(full), banner) == 0);
    assert(NVM_MockEraseCount() == 0);

    start();
    allowance = 0;
    assert(UART_Write(full, sizeof(full)));
    feed("$I\n");
    run(20);
    feed("?");
    run(20);
    assert(bit_istrue(cnc_runtime.execute, EXEC_STATUS_REPORT));
    allowance = sizeof(output) - 1U;
    run(100);
    snprintf(expected, sizeof(expected), "%s%s", info, idle_status);
    assert(strcmp(output + sizeof(full), expected) == 0);

    input_head = input_tail = output_length = 0;
    output[0] = '\0';
    allowance = 3;
    realtime = 0;
    NVM_MockReset();
    GCODE_Initialize();
    run(10);
    feed("\x18");
    run(10);
    allowance = sizeof(output) - 1U;
    run(100);
    snprintf(expected, sizeof(expected), "%s%s", banner, banner);
    assert(strcmp(output, expected) == 0);


    planner_init_result = true;
    start();

    cnc_runtime.position_steps[AXIS_X] = 800;
    planner_init_calls = 0U;
    planner_init_result = false;

    feed("\x18");
    run(50);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(planner_init_calls == 1U);
    assert(strcmp(output, banner) == 0);

    planner_init_result = true;
    feed("\x18");
    run(50);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(planner_init_calls == 2U);
    assert(planner_initial_position[AXIS_X] == 10.0f);

    snprintf(expected, sizeof(expected), "%s%s", banner, banner);
    assert(strcmp(output, expected) == 0);


    start();

    gcode_motion_block block = {0};
    float start_position[AXIS_COUNT] = {10.0f, 20.0f, 30.0f, 40.0f};
    float target_position[AXIS_COUNT];

    assert(SETTINGS_SetWorkCoordinateSystem(1, 100.0f, 0.0f, 0.0f, 0.0f));

    block.modal.wcs = 1;       // G55
    block.modal.units = 21;    // Millimeters
    block.modal.distance = 90; // Absolute
    bit_true(block.axis_words, bit(AXIS_X));
    block.axis_values[AXIS_X] = 2.0f;

    assert(GCODE_CalculateMotionTarget(&block, start_position, target_position) == MOTION_TARGET_OK);
    assert(target_position[AXIS_X] == 102.0f);
    assert(target_position[AXIS_Y] == 20.0f);
    puts("G-code protocol tests passed");
    return 0;
#endif
}
