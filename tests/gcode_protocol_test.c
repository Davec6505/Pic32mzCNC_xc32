#include "gcode_parser.h"
#include "uart4.h"
#include "uart_utils.h"
#include "settings_nvm_mock.h"
#include "tmr4_mock.h"
#include "planner.h"
#ifdef GCODE_MOTION_HANDOFF_TEST
#include "stepper.h"
#include "tmr_common.h"
#endif

#include <assert.h>
#include <float.h>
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

static uint32_t tmr23_stop_count;
static CNC_State state_at_stop;
static uint8_t execute_at_stop;

#ifdef GCODE_MOTION_HANDOFF_TEST
/* The real coordinator and stepper run here; only the timers are simulated. */
uint32_t LATDSET, LATDCLR, LATFSET, LATFCLR, LATGSET, LATGCLR;
uint32_t LATBSET, LATBCLR, LATCSET, LATCCLR;

uint32_t TMR23_FrequencyGet(void) { return 6250000U; }
void TMR23_CallbackRegister(TMR_CALLBACK callback, uintptr_t context)
{ (void)callback; (void)context; }
void TMR23_Start(void) {}
bool TMR23_IsRunning(void) { return false; }
bool TMR23_PeriodSet(uint32_t period) { (void)period; return true; }
uint32_t TMR23_CounterGet(void) { return 0U; }
void TMR23_Stop(void)
{
    state_at_stop = cnc_runtime.state;
    execute_at_stop = cnc_runtime.execute;
    tmr23_stop_count++;
}
void TMR4_Start(void) {}
void TMR4_Stop(void) {}
bool TMR4_IsRunning(void) { return false; }
void TMR4_PeriodSet(uint16_t period) { (void)period; }
uint16_t TMR4_CounterGet(void) { return 0U; }
void TMR4_CallbackRegister(TMR_CALLBACK callback, uintptr_t context)
{ (void)callback; (void)context; }
#else
void GCODE_StopMotion(void)
{
    state_at_stop = cnc_runtime.state;
    execute_at_stop = cnc_runtime.execute;
    tmr23_stop_count++;
}

bool GCODE_HandleCycleStop(void)
{
    (void)CNC_ExecuteTake(EXEC_CYCLE_STOP);
    return true;
}

bool GCODE_HandleCycleStart(void)
{
    (void)CNC_ExecuteTake(EXEC_CYCLE_START);
    return true;
}
#endif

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
static bool error_during_read;


#ifdef GCODE_MOTION_HANDOFF_TEST
#ifndef GCODE_REAL_PLANNER_TEST
static planner_result_t mock_planner_result;
static unsigned int mock_planner_calls;
static gcode_motion_block mock_accepted_blocks[PLANNER_BUFFER_SIZE];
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

#ifdef GCODE_MOTION_HANDOFF_TEST
bool planner_buffer_enqueue(const motion_plan_segment_t* plan)
{
    if (plan == NULL || planner_used == PLANNER_BUFFER_SIZE)
        return false;
    mock_accepted_blocks[planner_used++] = plan->command;
    return true;
}

/* The coordinator links against these; the mock queue never hands out blocks. */
bool planner_buffer_claim(motion_plan_segment_t* destination)
{ (void)destination; return false; }
bool planner_buffer_peek(uint32_t offset, motion_plan_segment_t** plan)
{ (void)offset; (void)plan; return false; }
bool planner_buffer_dequeue(motion_plan_segment_t* destination)
{ (void)destination; return false; }
bool planner_buffer_restart(void) { return false; }
bool planner_buffer_position(float position[AXIS_COUNT])
{
    memset(position, 0, sizeof(float) * AXIS_COUNT);
    return true;
}
#endif

#endif

#ifdef GCODE_MOTION_HANDOFF_TEST
#ifndef GCODE_REAL_PLANNER_TEST
planner_result_t planner_create_plan(const gcode_motion_block* block,
                                motion_plan_segment_t* plan)
{
    assert(block != NULL);
    assert(plan != NULL);
    mock_planner_calls++;
    if (mock_planner_result == PLANNER_RESULT_PLANNED) {
        assert(planner_used < PLANNER_BUFFER_SIZE);
        mock_accepted_blocks[planner_used] = *block;
        planner_used++;
    }
    return mock_planner_result;
}
#endif

// shared function to service pending motion from actual code
static void service_pending_motion(void)
{

    bool serviced = GCODE_ServicePendingMotion();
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
            case CMD_STATUS_REPORT: CNC_ExecuteSet(EXEC_STATUS_REPORT); break;
            case CMD_CYCLE_START: CNC_ExecuteSet(EXEC_CYCLE_START); break;
            case CMD_FEED_HOLD: CNC_ExecuteSet(EXEC_FEED_HOLD); break;
            case CMD_RESET: CNC_ExecuteSet(EXEC_RESET); break;
            default:
                assert(input_head < sizeof(input));
                input[input_head++] = byte;
                break;
        }
    }
}
static void run(size_t cycles)
{
    while (cycles-- != 0) {
        GCODE_Tasks(TEST_UPDATE_FREQUENCY_HZ);
#ifndef GCODE_MOTION_HANDOFF_TEST
        gcode_motion_block pending;
        if (GCODE_CurrentMotionBlock(&pending) == 0)
            assert(GCODE_MotionBlockAccepted());
#endif
    }
}
static void start(void)
{
    input_head = input_tail = output_length = 0;
    output[0] = '\0';
    allowance = sizeof(output) - 1U;
    errors = 0;
#ifndef GCODE_REAL_PLANNER_TEST
    planner_used = 0;
#ifdef GCODE_MOTION_HANDOFF_TEST
    mock_planner_result = PLANNER_RESULT_UNSUPPORTED_MOTION;
    mock_planner_calls = 0U;
#endif
#endif
    memset(&cnc_runtime, 0, sizeof(cnc_runtime));
#ifdef GCODE_MOTION_HANDOFF_TEST
    memset(&stepper_move, 0, sizeof(stepper_move));
#endif
    NVM_MockReset();
    GCODE_Initialize();
    run(10);
    assert(strcmp(output, banner) == 0);
    output_length = 0;
    output[0] = '\0';
}

int main(void)
{
    /* A hold request during a cycle must not be discarded. */
    start();
    cnc_runtime.state = STATE_CYCLE;

    feed("!");
    run(1);

#ifdef GCODE_MOTION_HANDOFF_TEST
    /* With nothing stepping, a hold pauses in place at once, without a response. */
    assert(cnc_runtime.state == STATE_HOLD);
    assert(bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_FEED_HOLD));
    assert(output_length == 0U);
    feed("?");
    run(50);
    assert(strcmp(output,
                  "<Hold:0|MPos:0.000,0.000,0.000,0.000|"
                  "WCO:0.000,0.000,0.000,0.000|Bf:64,1023>\r\n") == 0);
    output_length = 0U;
    output[0] = '\0';

    /* A second hold while held is discarded; a start then resumes the cycle. */
    feed("!");
    run(1);
    assert(cnc_runtime.state == STATE_HOLD);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_FEED_HOLD));
    feed("~");
    run(1);
    assert(cnc_runtime.state == STATE_CYCLE);
    assert(bit_isfalse(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_CYCLE_START));
    assert(output_length == 0U);
#else
    assert(cnc_runtime.state == STATE_CYCLE);
    assert(bit_istrue(cnc_runtime.execute, EXEC_FEED_HOLD));
#endif

#ifdef GCODE_MOTION_HANDOFF_TEST
    /* A start when nothing is held is discarded. */
    start();
    cnc_runtime.state = STATE_CYCLE;
    feed("~");
    run(1);
    assert(cnc_runtime.state == STATE_CYCLE);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_CYCLE_START));
    assert(output_length == 0U);

    /* A hold in Idle or Alarm changes nothing. */
    start();
    feed("!");
    run(1);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_FEED_HOLD));
    cnc_runtime.state = STATE_ALARM;
    feed("!");
    run(1);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_FEED_HOLD));

    /* Reset and alarm take priority over a pending hold or start. */
    start();
    cnc_runtime.state = STATE_CYCLE;
    CNC_ExecuteSet(EXEC_RESET | EXEC_FEED_HOLD);
    assert(!GCODE_HandleCycleStop());
    assert(cnc_runtime.state == STATE_CYCLE);
    assert(bit_istrue(cnc_runtime.execute, EXEC_FEED_HOLD));
    run(1);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(state_at_stop == STATE_CYCLE);

    start();
    cnc_runtime.state = STATE_HOLD;
    bit_true(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE);
    CNC_ExecuteSet(EXEC_CYCLE_START | EXEC_RESET);
    assert(!GCODE_HandleCycleStart());
    assert(cnc_runtime.state == STATE_HOLD);
    assert(bit_istrue(cnc_runtime.execute, EXEC_CYCLE_START));
    (void)CNC_ExecuteTake(EXEC_RESET | EXEC_CYCLE_START);
    CNC_ExecuteSet(EXEC_CYCLE_START | EXEC_ALARM);
    assert(!GCODE_HandleCycleStart());
    assert(cnc_runtime.state == STATE_HOLD);
    assert(bit_istrue(cnc_runtime.execute, EXEC_CYCLE_START));
#endif

    /* Reset during motion stops steps and reports uncertain position. */
    start();
    tmr23_stop_count = 0U;
    cnc_runtime.state = STATE_CYCLE;
    cnc_runtime.position_referenced = true;

    feed("\x18");
    run(1);

    assert(tmr23_stop_count == 1U);
    assert(state_at_stop == STATE_CYCLE);
    assert(bit_istrue(execute_at_stop, EXEC_RESET));
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!cnc_runtime.position_referenced);

    run(20);
    assert(strcmp(output, GRBL_BANNER_ABORT) == 0);

    /* $X unlocks without claiming that the machine was homed. */
    feed("$X\n");
    run(30);

    assert(cnc_runtime.state == STATE_IDLE);
    assert(!cnc_runtime.position_referenced);
    assert(strcmp(output, GRBL_BANNER_ABORT GRBL_MSG_UNLOCKED) == 0);


    /* A critical alarm must also request a motion stop. */
    start();
    tmr23_stop_count = 0U;
    cnc_runtime.state = STATE_CYCLE;

    CNC_ExecuteSet(EXEC_ALARM);
    run(1);

    assert(tmr23_stop_count == 1U);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(bit_istrue(execute_at_stop, EXEC_ALARM));
    assert(state_at_stop == STATE_CYCLE);

    /* A hard limit stops motion, loses position reference, and reports ALARM:1. */
    start();
    tmr23_stop_count = 0U;
    cnc_runtime.state = STATE_CYCLE;
    cnc_runtime.position_referenced = true;
    CNC_ExecuteSet(EXEC_ALARM | EXEC_HARD_LIMIT);
    run(1);
    assert(tmr23_stop_count == 1U);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!cnc_runtime.position_referenced);
    run(20);
    assert(strcmp(output, GRBL_ALARM_HARD_LIMIT) == 0);

    /* A pending welcome is not lost when a limit is active at startup. */
    start();
    GCODE_Initialize();
    CNC_ExecuteSet(EXEC_ALARM | EXEC_HARD_LIMIT);
    run(30);
    assert(strcmp(output, GRBL_BANNER GRBL_ALARM_HARD_LIMIT) == 0);

    /* A response already queued for transmission precedes the alarm. */
    start();
    allowance = 0U;
    feed("$G\n");
    run(30);
    CNC_ExecuteSet(EXEC_ALARM | EXEC_HARD_LIMIT);
    run(30);
    allowance = sizeof(output) - 1U;
    run(30);
    assert(strcmp(output, "[GC:G0 G54 G17 G21 G90 G94 M5 M9 T0 F0.000 S0.000]\r\n"
                          "ok\r\n" GRBL_ALARM_HARD_LIMIT) == 0);

    /* Reset and unlock cannot clear an active hard limit. */
    start();
    bit_atomic_true(cnc_runtime.limit_config, LIMIT_CONFIG_HARD);
    CNC_SampleLimits(LIMIT_AXIS_MASK & ~bit(AXIS_X));
    run(30);
    assert(strcmp(output, GRBL_ALARM_HARD_LIMIT) == 0);
    output_length = 0;
    output[0] = '\0';
    CNC_ExecuteSet(EXEC_RESET);
    run(30);
    assert(strcmp(output, GRBL_BANNER_HARD_LIMIT) == 0);
    assert(cnc_runtime.state == STATE_ALARM);
    output_length = 0;
    output[0] = '\0';
    feed("$X\n");
    run(30);
    assert(strcmp(output, GRBL_ERROR_ALARM) == 0);
    assert(cnc_runtime.state == STATE_ALARM);
    CNC_SampleLimits(LIMIT_AXIS_MASK);
    output_length = 0;
    output[0] = '\0';
    CNC_ExecuteSet(EXEC_RESET);
    run(30);
    assert(strcmp(output, GRBL_BANNER) == 0);
    assert(cnc_runtime.state == STATE_IDLE);

    /* Reset in Hold is treated as potentially interrupting motion. */
    start();
    tmr23_stop_count = 0U;
    cnc_runtime.state = STATE_HOLD;
    cnc_runtime.position_referenced = true;

    CNC_ExecuteSet(EXEC_RESET);
    run(1);

    assert(tmr23_stop_count == 1U);
    assert(state_at_stop == STATE_HOLD);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!cnc_runtime.position_referenced);

    run(20);
    assert(strcmp(output, GRBL_BANNER_ABORT) == 0);

    /* Reset while idle does not invalidate a referenced position. */
    start();
    cnc_runtime.position_referenced = true;

    CNC_ExecuteSet(EXEC_RESET);
    run(1);

    assert(cnc_runtime.state == STATE_IDLE);
    assert(cnc_runtime.position_referenced);

    run(20);
    assert(strcmp(output, GRBL_BANNER) == 0);

    /* Reset during Jog invalidates position. */
    start();
    cnc_runtime.state = STATE_JOG;
    cnc_runtime.position_referenced = true;
    CNC_ExecuteSet(EXEC_RESET);
    run(1);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!cnc_runtime.position_referenced);

    /* Reset during Homing also invalidates position. */
    start();
    cnc_runtime.state = STATE_HOMING;
    cnc_runtime.position_referenced = true;
    CNC_ExecuteSet(EXEC_RESET);
    run(1);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!cnc_runtime.position_referenced);

    /* Alarm and reset together require a new reset after entering Alarm. */
    start();
    tmr23_stop_count = 0U;
    cnc_runtime.state = STATE_CYCLE;

    CNC_ExecuteSet(EXEC_ALARM);
    CNC_ExecuteSet(EXEC_RESET);
    run(1);

    assert(cnc_runtime.state == STATE_ALARM);
    assert(tmr23_stop_count == 1U);
    assert(bit_istrue(execute_at_stop, EXEC_ALARM));
    assert(bit_istrue(execute_at_stop, EXEC_RESET));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_RESET));

    CNC_ExecuteSet(EXEC_RESET);
    run(1);

    assert(cnc_runtime.state == STATE_IDLE);
    assert(tmr23_stop_count == 2U);

#if defined(GCODE_REAL_PLANNER_TEST)
    // The production queue retains commands without preparing step geometry.
    start();
    assert(GCODE_SynchronizePlanner());
    const char* raw_commands[] = {
        "G0X30000000A2\n", "G2X1Y2I3J4F100\n",
        "G10L20P2X5\n", "$J=G91A1F25\n"
    };
    for (size_t i = 0; i < sizeof(raw_commands) / sizeof(raw_commands[0]); i++) {
        feed(raw_commands[i]);
        run(150);
        assert(GCODE_QueuePendingCommand());
        run(150);
    }
    assert(planner_buffer_count() == 4U);
    motion_plan_segment_t* raw;
    assert(planner_buffer_peek(0U, &raw));
    assert(raw->type == PLANNER_BLOCK_COMMAND);
    assert(raw->command.axis_values[AXIS_X] == 30000000.0f);
    assert(raw->command.axis_values[AXIS_A] == 2.0f);
    assert(raw->cruise.total_steps == 0U);
    assert(planner_buffer_peek(1U, &raw));
    assert(raw->command.modal.motion == G2);
    assert(raw->command.arc_offsets[AXIS_X] == 3.0f);
    assert(strcmp(raw->command.source, "G2X1Y2I3J4F100") == 0);
    assert(planner_buffer_peek(2U, &raw));
    assert(raw->command.nonmodal_command == G10);
    assert(raw->command.parameter_l == 20.0f);
    assert(planner_buffer_peek(3U, &raw));
    assert(bit_istrue(raw->command.flags, GCODE_JOG_ACTION));
    assert(strcmp(raw->command.source, "$J=G91A1F25") == 0);
    assert(strcmp(output, GRBL_OK GRBL_OK GRBL_OK GRBL_OK) == 0);
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        assert(cnc_runtime.position_steps[axis] == 0);
    feed("$C\n");
    run(100);
    assert(strcmp(output, GRBL_OK GRBL_OK GRBL_OK GRBL_OK GRBL_ERROR_IDLE) == 0);
    assert(cnc_runtime.state == STATE_IDLE);

    start();
    assert(GCODE_SynchronizePlanner());
    motion_plan_segment_t filler = {.type = PLANNER_BLOCK_COMMAND};
    for (unsigned int i = 0; i < PLANNER_BUFFER_SIZE; i++)
        assert(planner_buffer_enqueue(&filler));
    feed("G1X7F100\n");
    run(150);
    assert(GCODE_QueuePendingCommand());
    gcode_motion_block raw_pending;
    assert(GCODE_CurrentMotionBlock(&raw_pending) == 0);
    assert(output_length == 0U);
    assert(planner_buffer_dequeue(&filler));
    assert(GCODE_QueuePendingCommand());
    run(150);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_peek(PLANNER_BUFFER_SIZE - 1U, &raw));
    assert(raw->type == PLANNER_BLOCK_COMMAND);
    assert(raw->command.axis_values[AXIS_X] == 7.0f);

    start();
    assert(GCODE_SynchronizePlanner());
    cnc_runtime.state = STATE_ALARM;
    feed("$H\n");
    run(150);
    assert(GCODE_QueuePendingCommand());
    run(150);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!cnc_runtime.position_referenced);
    assert(planner_buffer_peek(0U, &raw));
    assert(raw->command.system_command == GCODE_SYSTEM_HOME);
    assert(strcmp(raw->command.source, "$H") == 0);

    // A real planner accepts a move before the protocol sends ok.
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

    // A full planner keeps the command pending until a slot is freed.
    start();
    assert(GCODE_SynchronizePlanner());

    motion_plan_segment_t dummy = {.type = PLANNER_BLOCK_COMMAND};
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

    // Reset discards a pending command and clears the full planner.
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

    // The second move starts from the previous queued position, not physical position.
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

    // A rejected target must not change the queued position or parser state.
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

    // Two received moves are planned and acknowledged in order.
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

    // Sub-step moves accumulate in planned position until they cross a step boundary.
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

    // A move whose step delta exceeds the planner's range is rejected.
    start();
    cnc_runtime.position_steps[AXIS_X] = -1600000000;
    assert(GCODE_SynchronizePlanner());

    feed("G0X20000000\n");
    run(100);

    bool handled = GCODE_ServicePendingMotion();
    run(100);

    assert(handled);
    assert(strcmp(output, GRBL_ERROR_INVALID_TARGET) == 0);
    assert(planner_buffer_count() == 0U);

    // Invalid axis scaling raises a reset-required alarm and rejects the command.
    start();
    assert(GCODE_SynchronizePlanner());

    SETTINGS_GetCurrent()->steps_per_mm[AXIS_X] = 0.0f;

    feed("G0X1\n");
    run(100);

    handled = GCODE_ServicePendingMotion();
    run(100);

    assert(!handled);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(bit_istrue(cnc_runtime.alarm_flags, ALARM_RESET_REQUIRED));
    assert(GCODE_CurrentMotionBlock(&block) == -1);
    assert(planner_buffer_count() == 0U);
    assert(strcmp(output, GRBL_MSG_PLANNER_ERROR) == 0);

    // Unlocking a recoverable alarm clears any queued planner segments.
    start();
    assert(GCODE_SynchronizePlanner());
    motion_plan_segment_t queued = {.type = PLANNER_BLOCK_COMMAND};
    assert(planner_buffer_enqueue(&queued));
    cnc_runtime.state = STATE_ALARM;
    feed("$X\n");
    run(100);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(planner_buffer_count() == 0U);
    assert(strcmp(output, GRBL_MSG_UNLOCKED) == 0);

    // Positive feed rates are retained without DDS resolution limits.
    start();
    assert(GCODE_SynchronizePlanner());

    feed("G1X1F0.000001\n");
    run(100);

    handled = GCODE_ServicePendingMotion();
    run(100);

    assert(handled);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_count() == 1U);
    assert(planner_buffer_peek(0U, &plan));
    assert(fabs(plan->cruise.nominal_step_rate - (80.0e-6 / 60.0)) < 1e-12);

    // Program end follows motion and must not report completion when only queued.
    start();
    assert(GCODE_SynchronizePlanner());
    feed("M2G0X1\n");
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(bit_istrue(block.flags, GCODE_PROGRAM_FLOW_ACTION));
    assert(block.program_flow == M2);
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_count() == 1U);
    assert(planner_buffer_peek(0U, &plan));
    assert(plan->type == PLANNER_BLOCK_MOTION);
    assert(bit_istrue(plan->flags, GCODE_PROGRAM_FLOW_ACTION));
    assert(plan->program_flow == M2);
    feed("$G\n");
    run(100);
    assert(strcmp(output, GRBL_OK
        "[GC:G1 G54 G17 G21 G90 G94 M5 M9 T0 F0.000 S0.000]\r\n" GRBL_OK) == 0);

    // Another small positive feed is retained by the real planner.
    start();
    assert(GCODE_SynchronizePlanner());

    feed("G1X1F0.0000088\n");
    run(100);
    service_pending_motion();
    run(100);

    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_count() == 1U);

    // Selected work offsets and planes reach the real planner through a queued block.
    start();
    assert(GCODE_SynchronizePlanner());
    assert(SETTINGS_SetWorkCoordinateSystem(1, 3.0f, 0.0f, 0.0f, 0.0f));
    feed("G55G18G0X1\n");
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(block.modal.wcs == 1U);
    assert(block.modal.plane == G18);
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_peek(0U, &plan));
    assert(plan->cruise.axis_steps[AXIS_X] == 320);
    feed("$G\n");
    run(100);
    assert(strcmp(output, GRBL_OK
        "[GC:G0 G55 G18 G21 G90 G94 M5 M9 T0 F0.000 S0.000]\r\n" GRBL_OK) == 0);

    // G53 uses machine coordinates for one block, even in incremental mode.
    start();
    cnc_runtime.position_steps[AXIS_X] = 800;
    assert(SETTINGS_SetWorkCoordinateSystem(0, 3.0f, 0.0f, 0.0f, 0.0f));
    assert(GCODE_SynchronizePlanner());
    feed("N42G91G53G0X2A1\nG91X1\n");
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(bit_istrue(block.flags, GCODE_MACHINE_COORDINATES));
    assert(bit_istrue(block.flags, GCODE_LINE_NUMBER_PRESENT));
    assert(block.line_number == 42U);
    service_pending_motion();
    run(100);
    assert(planner_buffer_peek(0U, &plan));
    assert(plan->cruise.axis_steps[AXIS_X] == -640);
    assert(plan->cruise.axis_steps[AXIS_A] == 80);
    assert(bit_istrue(plan->flags, GCODE_LINE_NUMBER_PRESENT));
    assert(plan->line_number == 42U);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(bit_isfalse(block.flags, GCODE_MACHINE_COORDINATES));
    service_pending_motion();
    run(100);
    assert(planner_buffer_peek(1U, &plan));
    assert(plan->cruise.axis_steps[AXIS_X] == 80);
    assert(bit_isfalse(plan->flags, GCODE_LINE_NUMBER_PRESENT));
    assert(strcmp(output, GRBL_OK GRBL_OK) == 0);

    // Inverse-time feed is converted using the total step count.
    start();
    assert(GCODE_SynchronizePlanner());
    feed("G93G1X1F2\n");
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(block.modal.feed_mode == G93);
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_count() == 1U);
    assert(planner_buffer_peek(0U, &plan));
    assert(fabs(plan->cruise.nominal_step_rate - (80.0 * 2.0 / 60.0)) < 1e-12);
    feed("G93G0X1\n");
    run(100);
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK GRBL_OK) == 0);
    assert(planner_buffer_count() == 1U);

    // Cancel motion without adding a planner segment; later axes are rejected.
    start();
    assert(GCODE_SynchronizePlanner());
    feed("G80\nX1\n");
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(block.modal.motion == G80);
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK GRBL_ERROR_AXIS_WITHOUT_MOTION) == 0);
    assert(planner_buffer_count() == 0U);
    feed("$G\n");
    run(100);
    assert(strstr(output, "[GC:G80 G54") != NULL);

    // Dwell is queued after earlier motion and before motion in the same block.
    start();
    assert(GCODE_SynchronizePlanner());
    feed("G0X1\nG4P2.5G0X2\nG0X3\n");
    run(100);
    service_pending_motion();
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(bit_istrue(block.flags, GCODE_DWELL_ACTION));
    assert(block.dwell_seconds == 2.5f);
    service_pending_motion();
    run(100);
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK GRBL_OK GRBL_OK) == 0);
    assert(planner_buffer_count() == 3U);
    assert(planner_buffer_peek(0U, &plan));
    assert(plan->type == PLANNER_BLOCK_MOTION);
    assert(plan->cruise.axis_steps[AXIS_X] == 80);
    assert(planner_buffer_peek(1U, &plan));
    assert(plan->type == PLANNER_BLOCK_MOTION);
    assert(bit_istrue(plan->flags, GCODE_DWELL_ACTION));
    assert(plan->dwell_seconds == 2.5f);
    assert(plan->cruise.axis_steps[AXIS_X] == 80);
    assert(planner_buffer_peek(2U, &plan));
    assert(plan->type == PLANNER_BLOCK_MOTION);
    assert(plan->cruise.axis_steps[AXIS_X] == 80);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);

    // Standalone zero-duration dwell remains an ordered queue entry.
    start();
    assert(GCODE_SynchronizePlanner());
    feed("G80\nG4P0\n");
    run(100);
    service_pending_motion();
    run(100);
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK GRBL_OK) == 0);
    assert(planner_buffer_count() == 1U);
    assert(planner_buffer_peek(0U, &plan));
    assert(plan->type == PLANNER_BLOCK_DWELL);
    assert(plan->dwell_seconds == 0.0f);

    // A combined dwell and move requires only one queue slot.
    start();
    assert(GCODE_SynchronizePlanner());
    for (unsigned int i = 0; i < PLANNER_BUFFER_SIZE - 1U; i++)
        assert(planner_buffer_enqueue(&dummy));
    feed("G4P1G0X1\n");
    run(100);
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_count() == PLANNER_BUFFER_SIZE);
    assert(planner_buffer_peek(PLANNER_BUFFER_SIZE - 1U, &plan));
    assert(plan->type == PLANNER_BLOCK_MOTION);
    assert(bit_istrue(plan->flags, GCODE_DWELL_ACTION));
    assert(plan->dwell_seconds == 1.0f);
    assert(plan->cruise.axis_steps[AXIS_X] == 80);

    // A full queue must not advance the position of a sub-step dwell block.
    start();
    assert(GCODE_SynchronizePlanner());
    for (unsigned int i = 0; i < PLANNER_BUFFER_SIZE; i++)
        assert(planner_buffer_enqueue(&dummy));
    feed("G91G4P1X0.004\nG0X0.003\n");
    run(100);
    service_pending_motion();
    run(100);
    assert(output_length == 0U);
    assert(planner_buffer_dequeue(&dummy));
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_peek(PLANNER_BUFFER_SIZE - 1U, &plan));
    assert(plan->type == PLANNER_BLOCK_DWELL);
    assert(planner_buffer_dequeue(&dummy));
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK GRBL_OK) == 0);
    assert(planner_buffer_peek(PLANNER_BUFFER_SIZE - 1U, &plan));
    assert(plan->type == PLANNER_BLOCK_MOTION);
    assert(plan->cruise.axis_steps[AXIS_X] == 1);

    // Invalid accompanying motion does not queue the dwell.
    start();
    assert(GCODE_SynchronizePlanner());
    feed("G4P1G93G1X30000000F2\n");
    run(100);
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_ERROR_INVALID_TARGET) == 0);
    assert(planner_buffer_count() == 0U);

    // Accessory actions precede motion and retain their modal values.
    start();
    assert(GCODE_SynchronizePlanner());
    feed("M3S12000M8G1X1F100\n");
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(bit_istrue(block.flags, GCODE_SPINDLE_ACTION));
    assert(bit_istrue(block.flags, GCODE_COOLANT_ACTION));
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_count() == 1U);
    assert(planner_buffer_peek(0U, &plan));
    assert(plan->type == PLANNER_BLOCK_MOTION);
    assert(bit_istrue(plan->flags, GCODE_SPINDLE_ACTION));
    assert(bit_istrue(plan->flags, GCODE_COOLANT_ACTION));
    assert(plan->spindle == M3);
    assert(plan->spindle_speed == 12000.0f);
    assert(bit_istrue(plan->coolant, GCODE_COOLANT_FLOOD));
    assert(plan->cruise.axis_steps[AXIS_X] == 80);
    feed("$G\n");
    run(100);
    assert(strcmp(output, GRBL_OK
        "[GC:G1 G54 G17 G21 G90 G94 M3 M8 T0 F100.000 S12000.000]\r\n" GRBL_OK) == 0);

    // A mixed block is published atomically in execution order.
    start();
    assert(GCODE_SynchronizePlanner());
    for (unsigned int i = 0; i < PLANNER_BUFFER_SIZE - 1U; i++)
        assert(planner_buffer_enqueue(&dummy));
    feed("N42M3S500M8G4P2G1X1F100M2\n");
    run(100);
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_count() == PLANNER_BUFFER_SIZE);
    assert(planner_buffer_peek(PLANNER_BUFFER_SIZE - 1U, &plan));
    assert(plan->type == PLANNER_BLOCK_MOTION);
    assert(bit_istrue(plan->flags, GCODE_LINE_NUMBER_PRESENT));
    assert(bit_istrue(plan->flags, GCODE_SPINDLE_ACTION));
    assert(bit_istrue(plan->flags, GCODE_COOLANT_ACTION));
    assert(bit_istrue(plan->flags, GCODE_DWELL_ACTION));
    assert(bit_istrue(plan->flags, GCODE_PROGRAM_FLOW_ACTION));
    assert(plan->line_number == 42U);
    assert(plan->spindle == M3 && plan->spindle_speed == 500.0f);
    assert(bit_istrue(plan->coolant, GCODE_COOLANT_FLOOD));
    assert(plan->dwell_seconds == 2.0f);
    assert(plan->cruise.axis_steps[AXIS_X] == 80);
    assert(plan->program_flow == M2);

    // Arc words and subsequent commands remain raw data in queue order.
    start();
    assert(GCODE_SynchronizePlanner());
    feed("G0X1\nN9G3X0Y1Z1A2I-1J0F60\nG3X0Y1I0J-1\nG0X2\n");
    for (unsigned int i = 0U; i < 4U; i++) {
        run(100);
        service_pending_motion();
    }
    run(100);
    assert(strcmp(output, GRBL_OK GRBL_OK GRBL_OK GRBL_OK) == 0);
    assert(planner_buffer_count() == 4U);
    assert(planner_buffer_peek(1U, &plan));
    assert(plan->type == PLANNER_BLOCK_ARC);
    assert(bit_istrue(plan->flags, GCODE_LINE_NUMBER_PRESENT));
    assert(plan->line_number == 9U);
    assert(plan->command.modal.plane == G17 && plan->command.modal.motion == G3);
    assert(plan->command.arc_offsets[AXIS_X] == -1.0f);
    assert(plan->command.axis_values[AXIS_Z] == 1.0f);
    assert(plan->command.axis_values[AXIS_A] == 2.0f);
    assert(planner_buffer_peek(2U, &plan));
    assert(plan->type == PLANNER_BLOCK_ARC);
    assert(plan->command.arc_offsets[AXIS_Y] == -1.0f);
    assert(planner_buffer_peek(3U, &plan));
    assert(plan->type == PLANNER_BLOCK_COMMAND);
    assert(plan->command.modal.motion == G0);
    assert(plan->command.axis_values[AXIS_X] == 2.0f);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);
    assert(cnc_runtime.position_steps[AXIS_A] == 0);

    // Radius-form arcs retain plane, direction, and programmed values.
    start();
    assert(GCODE_SynchronizePlanner());
    feed("G20G18G3Z1X1R1F2\n");
    run(100);
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_peek(0U, &plan));
    assert(plan->type == PLANNER_BLOCK_ARC);
    assert(plan->command.modal.plane == G18 && plan->command.modal.motion == G3);
    assert(plan->command.modal.units == G20);
    assert(plan->command.axis_values[AXIS_X] == 1.0f);
    assert(plan->command.axis_values[AXIS_Z] == 1.0f);
    assert(bit_istrue(plan->command.flags, GCODE_ARC_RADIUS_WORD));
    assert(plan->command.arc_radius == 1.0f);
    assert(fabsf(plan->command.modal.feed_rate - 50.8f) < 0.0001f);

    // A full queue retains an arc block until it can be accepted.
    start();
    assert(GCODE_SynchronizePlanner());
    for (unsigned int i = 0; i < PLANNER_BUFFER_SIZE; i++)
        assert(planner_buffer_enqueue(&dummy));
    feed("G2X1Y1R1F60\n");
    run(100);
    service_pending_motion();
    run(100);
    assert(output_length == 0U);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(planner_buffer_dequeue(&dummy));
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_peek(PLANNER_BUFFER_SIZE - 1U, &plan));
    assert(plan->type == PLANNER_BLOCK_ARC);
    assert(plan->command.modal.motion == G2);
    assert(plan->command.arc_radius == 1.0f);

    puts("Real planner handoff test passed");
    return 0;
#elif defined(GCODE_MOTION_HANDOFF_TEST)
    start();

    // test calling coordinator when no command is waiting is safe
    bool idle_service = GCODE_ServicePendingMotion();
    assert(idle_service);
    assert(mock_planner_calls == 0U);
    assert(output_length == 0U);

    // Alarm blocks a pending move; reset discards it before service resumes.
    feed("G0X1\n");
    run(100);
    cnc_runtime.state = STATE_ALARM;
    mock_planner_result = PLANNER_RESULT_PLANNED;
    bool alarm_service = GCODE_ServicePendingMotion();
    assert(!alarm_service);
    assert(mock_planner_calls == 0U);
    gcode_motion_block alarm_block;
    assert(GCODE_CurrentMotionBlock(&alarm_block) == 0);
    assert(output_length == 0U);

    feed("\x18");
    run(100);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(GCODE_CurrentMotionBlock(&alarm_block) == -1);
    assert(GCODE_ServicePendingMotion());
    assert(mock_planner_calls == 0U);
    assert(strcmp(output, banner) == 0);

    start();
    // A pending block remains available until the planner accepts it.
    feed("G0X1\n");
    run(100);
    assert(output_length == 0U);

    gcode_motion_block block;
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(block.modal.motion == G0);
    assert(block.axis_words == bit(AXIS_X));
    assert(block.axis_values[AXIS_X] == 1.0f);

    bool serviced;
    // A full planner defers acknowledgment; a later acceptance sends ok.
    start();
    feed("G0X1\n");
    run(100);
    mock_planner_result = PLANNER_RESULT_FULL;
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

    // A rejected feed move reports an error without committing its modal state.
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

    // Program flow is retained until the mock queue accepts the whole block.
    start();
    feed("M30G0X1\n");
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(bit_istrue(block.flags, GCODE_PROGRAM_FLOW_ACTION));
    assert(block.program_flow == M30);
    assert(block.axis_values[AXIS_X] == 1.0f);
    mock_planner_result = PLANNER_RESULT_PLANNED;
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_used == 1U);
    assert(mock_accepted_blocks[0].program_flow == M30);
    assert(mock_accepted_blocks[0].axis_values[AXIS_X] == 1.0f);
    feed("$G\n");
    run(100);
    assert(strstr(output, "[GC:G1 G54 G17 G21 G90 G94 M5 M9") != NULL);

    // A dwell duration and its associated move stay together in the test block.
    start();
    feed("G4P2.5G0X1\n");
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(bit_istrue(block.flags, GCODE_DWELL_ACTION));
    assert(block.dwell_seconds == 2.5f);
    assert(block.axis_values[AXIS_X] == 1.0f);
    mock_planner_result = PLANNER_RESULT_PLANNED;
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_used == 1U);
    assert(bit_istrue(mock_accepted_blocks[0].flags, GCODE_DWELL_ACTION));
    assert(mock_accepted_blocks[0].dwell_seconds == 2.5f);

    // Unsupported motion maps to the GRBL unsupported-command response.
    start();
    feed("G0X1\n");
    run(100);

    mock_planner_result = PLANNER_RESULT_UNSUPPORTED_MOTION;
    service_pending_motion();
    run(100);

    assert(strcmp(output, GRBL_ERROR_UNSUPPORTED) == 0);

    // Invalid feed maps to the GRBL missing-feed response.
    start();
    feed("G0X1\n");
    run(100);

    mock_planner_result = PLANNER_RESULT_INVALID_FEED;
    service_pending_motion();
    run(100);

    assert(strcmp(output, GRBL_ERROR_NO_FEED) == 0);

    // An internal planner error rejects the command and requires reset.
    start();
    feed("G0X1\nG0X2\n");
    run(100);

    mock_planner_result = PLANNER_RESULT_ERROR;
    serviced = GCODE_ServicePendingMotion();
    run(100);

    assert(!serviced);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(bit_istrue(cnc_runtime.alarm_flags, ALARM_RESET_REQUIRED));
    assert(GCODE_CurrentMotionBlock(&block) == -1);
    assert(strcmp(output, GRBL_MSG_PLANNER_ERROR) == 0);

    feed("$X\n");
    run(100);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(strcmp(output, GRBL_MSG_PLANNER_ERROR GRBL_ERROR_ALARM) == 0);

    feed("\x18");
    run(100);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(GCODE_CurrentMotionBlock(&block) == -1);
    assert(mock_planner_calls == 1U);
    assert(strcmp(output, GRBL_MSG_PLANNER_ERROR GRBL_ERROR_ALARM GRBL_BANNER) == 0);

    // A planner-fault response and later unlock rejection survive output backpressure.
    start();
    feed("G0X1\n");
    run(100);
    allowance = 0;
    uint8_t full_alarm_queue[UART_OUTPUT_BUFFER_SIZE];
    memset(full_alarm_queue, 'x', sizeof(full_alarm_queue));
    assert(UART_Write(full_alarm_queue, sizeof(full_alarm_queue)));
    mock_planner_result = PLANNER_RESULT_ERROR;
    assert(!GCODE_ServicePendingMotion());
    feed("$X\n");
    run(100);
    assert(output_length == 0U);
    allowance = sizeof(output) - 1U;
    run(300);
    assert(memcmp(output, full_alarm_queue, sizeof(full_alarm_queue)) == 0);
    assert(strcmp(output + sizeof(full_alarm_queue),
                  GRBL_MSG_PLANNER_ERROR GRBL_ERROR_ALARM) == 0);

    // A test queue sees complete accessory actions before accepting the block.
    start();
    feed("M3S12000M8G1X1F100\n");
    run(100);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    assert(bit_istrue(block.flags, GCODE_SPINDLE_ACTION));
    assert(bit_istrue(block.flags, GCODE_COOLANT_ACTION));
    assert(block.modal.spindle == M3);
    assert(block.modal.spindle_speed == 12000.0f);
    assert(bit_isfalse(block.modal.coolant, GCODE_COOLANT_MIST));
    assert(bit_istrue(block.modal.coolant, GCODE_COOLANT_FLOOD));
    mock_planner_result = PLANNER_RESULT_FULL;
    service_pending_motion();
    assert(output_length == 0U);
    assert(GCODE_CurrentMotionBlock(&block) == 0);
    mock_planner_result = PLANNER_RESULT_PLANNED;
    service_pending_motion();
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_used == 1U);
    assert(bit_istrue(mock_accepted_blocks[0].flags, GCODE_SPINDLE_ACTION));
    assert(bit_istrue(mock_accepted_blocks[0].flags, GCODE_COOLANT_ACTION));
    assert(mock_accepted_blocks[0].modal.spindle_speed == 12000.0f);

    // Distinct action blocks are retained in acceptance order.
    start();
    feed("M3S500\nG4P2\nM30\n");
    mock_planner_result = PLANNER_RESULT_PLANNED;
    for (unsigned int i = 0; i < 3U; i++) {
        run(100);
        service_pending_motion();
    }
    run(100);
    assert(strcmp(output, GRBL_OK GRBL_OK GRBL_OK) == 0);
    assert(planner_used == 3U);
    assert(bit_istrue(mock_accepted_blocks[0].flags, GCODE_SPINDLE_ACTION));
    assert(mock_accepted_blocks[0].modal.spindle_speed == 500.0f);
    assert(bit_istrue(mock_accepted_blocks[1].flags, GCODE_DWELL_ACTION));
    assert(mock_accepted_blocks[1].dwell_seconds == 2.0f);
    assert(bit_istrue(mock_accepted_blocks[2].flags, GCODE_PROGRAM_FLOW_ACTION));
    assert(mock_accepted_blocks[2].program_flow == M30);

    // Parsed commands are retained in order, without calculating motion.
    start();
    const char* raw_lines[] = {
        "G10L2P1X1A2\n", "G28\n", "G28.1\n", "G30\n", "G30.1\n",
        "G92X3\n", "G92.1\n", "G43.1Z2\n", "G49\n",
        "G38.2Z-1F10\n", "G38.3Z-2\n", "G38.4Z-3\n", "G38.5Z-4\n",
        "$J=G91A1F25\n", "G91.1M1\n"
    };
    for (size_t i = 0; i < sizeof(raw_lines) / sizeof(raw_lines[0]); i++) {
        feed(raw_lines[i]);
        run(150);
        assert(GCODE_CurrentMotionBlock(&block) == 0);
        assert(GCODE_QueuePendingCommand());
        run(150);
    }
    assert(planner_used == sizeof(raw_lines) / sizeof(raw_lines[0]));
    assert(mock_accepted_blocks[0].nonmodal_command == G10);
    assert(mock_accepted_blocks[0].parameter_l == 2.0f);
    assert(mock_accepted_blocks[0].parameter_p == 1.0f);
    assert(mock_accepted_blocks[0].axis_values[AXIS_A] == 2.0f);
    assert(mock_accepted_blocks[1].nonmodal_command == G28);
    assert(mock_accepted_blocks[2].nonmodal_command == G28_1);
    assert(mock_accepted_blocks[3].nonmodal_command == G30);
    assert(mock_accepted_blocks[4].nonmodal_command == G30_1);
    assert(mock_accepted_blocks[5].nonmodal_command == G92);
    assert(mock_accepted_blocks[6].nonmodal_command == G92_1);
    assert(mock_accepted_blocks[7].tool_length_command == G43_1);
    assert(mock_accepted_blocks[8].tool_length_command == G49);
    assert(mock_accepted_blocks[9].modal.motion == G38_2);
    assert(mock_accepted_blocks[10].modal.motion == G38_3);
    assert(mock_accepted_blocks[11].modal.motion == G38_4);
    assert(mock_accepted_blocks[12].modal.motion == G38_5);
    assert(bit_istrue(mock_accepted_blocks[13].flags, GCODE_JOG_ACTION));
    assert(mock_accepted_blocks[13].axis_values[AXIS_A] == 1.0f);
    assert(strcmp(mock_accepted_blocks[14].source, "G91.1M1") == 0);
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        assert(cnc_runtime.position_steps[axis] == 0);
    feed("$G\n");
    run(150);
    assert(strstr(output, "[GC:G38.5 G54 G17 G21 G90 G94") != NULL);

    start();
    feed("$C\nG10L2P1\nG10L3P1X1\nG10L2P1.5X1\n"
         "G92\nG43.1X1\nG10L2P1X1G1\nG38.2F1\n"
         "G281\nG2X1I1K1F10\n");
    run(500);
    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_ERROR_NO_AXIS
        GRBL_ERROR_UNSUPPORTED GRBL_ERROR_UNSUPPORTED GRBL_ERROR_NO_AXIS
        GRBL_ERROR_TOOL_LENGTH_AXIS GRBL_ERROR_AXIS_CONFLICT
        GRBL_ERROR_NO_AXIS GRBL_ERROR_UNSUPPORTED GRBL_ERROR_UNUSED_WORDS) == 0);
    assert(planner_used == 0U);

    start();
    SETTINGS_GetCurrent()->homing_enable = 0U;
    feed("$H\n");
    run(100);
    assert(strcmp(output, GRBL_ERROR_HOMING_DISABLED) == 0);
    assert(planner_used == 0U);

    start();
    feed("$J=X1\n$J=F10\n$J=G1X1F10\n$J=G91X1F10M3\n");
    run(250);
    assert(strcmp(output, GRBL_ERROR_MISSING_VALUE GRBL_ERROR_MISSING_VALUE
        GRBL_ERROR_UNSUPPORTED GRBL_ERROR_UNSUPPORTED) == 0);
    assert(planner_used == 0U);

    puts("G-code motion handoff tests passed");
    return 0;
#else

    // Check mode validates syntax without calculating step rates.
    start();
    feed("$C\nG1X1F0.0000087\nG1X1F0.0000088\n");
    run(200);

    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_OK GRBL_OK) == 0);
    assert(planner_used == 0U);

    // Slow positive feeds remain parser data until motion is implemented.
    start();
    feed("$C\nG1X1F0.000001\n");
    run(200);

    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_OK) == 0);

    // Check mode updates modal state but does not move the machine.
    feed("$G\n");
    run(100);

    assert(strcmp(output + strlen(GRBL_MSG_CHECK_ENABLED GRBL_OK),
        "[GC:G1 G54 G17 G21 G90 G94 M5 M9 T0 F0.000 S0.000]\r\n" GRBL_OK) == 0);
    assert(planner_used == 0U);

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        assert(cnc_runtime.position_steps[axis] == 0);

    // Check mode does not calculate offsets.
    start();
    SETTINGS_GetCurrent()->wcs[0][AXIS_X] = NAN;
    feed("$C\nG53\nG53G0X1\nG53G53X2\nG0X1\n");
    run(200);
    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_OK GRBL_OK
                          GRBL_ERROR_MODAL_GROUP GRBL_OK) == 0);
    assert(planner_used == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);

    // Check mode validates arc words without calculating arc geometry.
    start();
    feed("$C\nG0X1\nG3X0Y1I-1J0Z1A2F60\nG2X1Y0I0J-1\n"
         "G2X1Y0I-1J0\nG2Z1I1\nG2X2I0J0\nG2X2R0.1\n"
         "G2X0I-1R1\nG2X0\nG53G2X0I-1\n$G\n");
    run(800);
    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_OK GRBL_OK GRBL_OK GRBL_OK
        GRBL_ERROR_ARC_PLANE_AXIS GRBL_OK GRBL_OK
        GRBL_ERROR_UNUSED_WORDS GRBL_ERROR_ARC_OFFSETS GRBL_ERROR_G53_MOTION
        "[GC:G2 G54 G17 G21 G90 G94 M5 M9 T0 F60.000 S0.000]\r\n" GRBL_OK) == 0);
    assert(planner_used == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);
    assert(cnc_runtime.position_steps[AXIS_A] == 0);

    // Program end resets GRBL's specified modes but preserves units, F, S and T.
    start();
    feed("$C\nG20G91G19G55G93F2M3S500T3\nM8\nM0\nM1\nM2F2\n$G\n"
         "G91M30\n$G\nM0M2\n");
    run(600);
    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_OK GRBL_OK GRBL_OK
        GRBL_OK GRBL_MSG_PROGRAM_END
        "[GC:G1 G54 G17 G20 G90 G94 M5 M9 T3 F2.000 S500.000]\r\n" GRBL_OK
        GRBL_MSG_PROGRAM_END
        "[GC:G1 G54 G17 G20 G90 G94 M5 M9 T3 F2.000 S500.000]\r\n" GRBL_OK
        GRBL_ERROR_MODAL_GROUP) == 0);
    assert(cnc_runtime.state == STATE_CHECK_MODE);
    assert(planner_used == 0U);

    // Dwell validates its required P word without delaying check mode.
    start();
    feed("$C\nG4P0\nG4P2.5G0X1\nG4\nG4P-1\nG4P1P2\n"
         "P1\nG4G53P1\n$G\n");
    run(500);
    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_OK GRBL_OK
        GRBL_ERROR_MISSING_VALUE GRBL_ERROR_NEGATIVE GRBL_ERROR_WORD_REPEATED
        GRBL_ERROR_UNUSED_WORDS GRBL_ERROR_MODAL_GROUP
        "[GC:G0 G54 G17 G21 G90 G94 M5 M9 T0 F0.000 S0.000]\r\n" GRBL_OK) == 0);
    assert(planner_used == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);

    // Inverse-time feed is per block and is not converted as a linear unit.
    start();
    SETTINGS_GetCurrent()->report_inches = 1;
    feed("$C\nG20G93G1X1F2\n$G\nG1X2\nG94G1X3\n$G\nG21G94F100\n$G\n");
    run(300);
    const char* inverse_modes =
        "[GC:G1 G54 G17 G20 G90 G93 M5 M9 T0 F2.000 S0.000]\r\n" GRBL_OK;
    const char* units_modes =
        "[GC:G1 G54 G17 G21 G90 G94 M5 M9 T0 F3.937 S0.000]\r\n" GRBL_OK;
    char inverse_expected[256];
    snprintf(inverse_expected, sizeof(inverse_expected), "%s%s%s%s%s%s%s%s",
             GRBL_MSG_CHECK_ENABLED, GRBL_OK, inverse_modes,
             GRBL_ERROR_NO_FEED, GRBL_ERROR_NO_FEED, inverse_modes,
             GRBL_OK, units_modes);
    assert(strcmp(output, inverse_expected) == 0);
    assert(planner_used == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);

    // Inverse-time feed is accepted without calculating a step rate.
    start();
    feed("$C\nG93G1X1F0.000001\nG93G1X1F0.00001\n");
    run(200);
    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_OK GRBL_OK) == 0);
    assert(planner_used == 0U);

    // Both commands are retained independently of step geometry.
    start();
    feed("$C\nG1X0.001F0.000001\nG1X0.01\n");
    run(200);

    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_OK GRBL_OK) == 0);
    assert(planner_used == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);

    // Geometric limits are not calculated in check mode.
    start();

    cnc_runtime.position_steps[AXIS_X] = -1600000000;
    feed("$C\nG1X20000000F100\n");
    run(200);
    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_OK) == 0);
    
    feed("$G\nG0X-19900000\n");
    run(200);

    char check_expected[256];
    snprintf(check_expected, sizeof(check_expected), "%s%s%s%s",
            GRBL_MSG_CHECK_ENABLED, GRBL_OK,
            "[GC:G1 G54 G17 G21 G90 G94 M5 M9 T0 F100.000 S0.000]\r\n" GRBL_OK,
            GRBL_OK);

    assert(strcmp(output, check_expected) == 0);
    assert(planner_used == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == -1600000000);

    // Plane and work-coordinate groups validate independently and roll back on error.
    start();
    feed("$C\nG54G17\nG55G18\nG56G19\nG57\nG58\nG59\n$G\n"
         "G17G19\nG54G55\nG55.1\nG18.1\n$G\n");
    run(400);
    const char* selected_modes =
        "[GC:G0 G59 G19 G21 G90 G94 M5 M9 T0 F0.000 S0.000]\r\n" GRBL_OK;
    snprintf(check_expected, sizeof(check_expected),
             "%s%s%s%s%s%s%s%s%s%s%s%s%s",
             GRBL_MSG_CHECK_ENABLED, GRBL_OK, GRBL_OK, GRBL_OK,
             GRBL_OK, GRBL_OK, GRBL_OK, selected_modes,
             GRBL_ERROR_MODAL_GROUP, GRBL_ERROR_MODAL_GROUP,
             GRBL_ERROR_UNSUPPORTED, GRBL_ERROR_UNSUPPORTED, selected_modes);
    assert(strcmp(output, check_expected) == 0);
    assert(planner_used == 0U);
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        assert(cnc_runtime.position_steps[axis] == 0);

    // G80 cancels modal movement, rejects axis words, and rolls back on errors.
    start();
    feed("$C\nG80\nX1\nG53X1\nG0G80\n$G\nG0X1\n$G\n");
    run(500);
    assert(strcmp(output,
        GRBL_MSG_CHECK_ENABLED GRBL_OK GRBL_ERROR_AXIS_WITHOUT_MOTION
        GRBL_ERROR_G53_MOTION GRBL_ERROR_MODAL_GROUP
        "[GC:G80 G54 G17 G21 G90 G94 M5 M9 T0 F0.000 S0.000]\r\n" GRBL_OK
        GRBL_OK "[GC:G0 G54 G17 G21 G90 G94 M5 M9 T0 F0.000 S0.000]\r\n" GRBL_OK) == 0);
    assert(planner_used == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);

    // Fixed GRBL modes accept valid forms and reject conflicting or fractional variants.
    start();
    feed("$C\nG40G61G91.1000G90\nG40G40\nG61G61\nG91.1G91.10\n"
         "G90.1\nG61.1\nG40.1\nG91.10000001\n$G\n");
    run(300);
    snprintf(check_expected, sizeof(check_expected),
             "%s%s%s%s%s%s%s%s%s%s",
             GRBL_MSG_CHECK_ENABLED, GRBL_OK,
             GRBL_ERROR_MODAL_GROUP, GRBL_ERROR_MODAL_GROUP, GRBL_ERROR_MODAL_GROUP,
             GRBL_ERROR_UNSUPPORTED, GRBL_ERROR_UNSUPPORTED,
             GRBL_ERROR_UNSUPPORTED, GRBL_ERROR_UNSUPPORTED, parser_state);
    assert(strcmp(output, check_expected) == 0);
    assert(planner_used == 0U);

    // Line numbers and tool selections are validated and reported without motion.
    start();
    feed("$C\nN100T2.9\n$G\nN10000000T255\n$G\n"
         "T255.9\nN10000001\nT-1\nN-1\nN1N2\nT1T2\n$G\n");
    run(400);
    const char* tool_two =
        "[GC:G0 G54 G17 G21 G90 G94 M5 M9 T2 F0.000 S0.000]\r\n" GRBL_OK;
    const char* tool_max =
        "[GC:G0 G54 G17 G21 G90 G94 M5 M9 T255 F0.000 S0.000]\r\n" GRBL_OK;
    char tool_expected[384];
    snprintf(tool_expected, sizeof(tool_expected),
             "%s%s%s%s%s%s%s%s%s%s%s%s",
             GRBL_MSG_CHECK_ENABLED, GRBL_OK, tool_two, GRBL_OK, tool_max,
             GRBL_ERROR_TOOL_NUMBER, GRBL_ERROR_LINE_NUMBER,
             GRBL_ERROR_NEGATIVE, GRBL_ERROR_NEGATIVE,
             GRBL_ERROR_WORD_REPEATED, GRBL_ERROR_WORD_REPEATED, tool_max);
    assert(strcmp(output, tool_expected) == 0);
    assert(planner_used == 0U);

    // Accessory words update check-mode state without operating hardware.
    start();
    feed("$C\nM3S12000M7\nM8\n$G\nM9\n$G\nM4S500\n$G\n"
         "M3M5\nS-1\nS1S2\nM8M9\nM7M8\nM9M7\nM3.00000001\n$G\n");
    run(500);
    const char* both_coolants =
        "[GC:G0 G54 G17 G21 G90 G94 M3 M7 M8 T0 F0.000 S12000.000]\r\n" GRBL_OK;
    const char* coolant_off =
        "[GC:G0 G54 G17 G21 G90 G94 M3 M9 T0 F0.000 S12000.000]\r\n" GRBL_OK;
    const char* reverse_spindle =
        "[GC:G0 G54 G17 G21 G90 G94 M4 M9 T0 F0.000 S500.000]\r\n" GRBL_OK;
    char accessory_expected[512];
    snprintf(accessory_expected, sizeof(accessory_expected),
             "%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s",
             GRBL_MSG_CHECK_ENABLED, GRBL_OK, GRBL_OK, both_coolants, GRBL_OK,
             coolant_off, GRBL_OK, reverse_spindle, GRBL_ERROR_MODAL_GROUP,
             GRBL_ERROR_NEGATIVE, GRBL_ERROR_WORD_REPEATED,
             GRBL_ERROR_MODAL_GROUP, GRBL_ERROR_MODAL_GROUP, GRBL_ERROR_MODAL_GROUP,
             GRBL_ERROR_UNSUPPORTED, reverse_spindle);
    assert(strcmp(output, accessory_expected) == 0);
    assert(planner_used == 0U);
    assert(NVM_MockEraseCount() == 0U);

    // Convert physical steps for all four axes and propagate synchronization failures.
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
    
    // System commands, comments, queued motion, and help have ordered responses.
    start();


    feed("$i\r\n (note)\nG0X1\n$\n");
    run(300);
    char expected[512];
    snprintf(expected, sizeof(expected), "%sok\r\nok\r\n"
             GRBL_HELP, info);
    assert(strcmp(output, expected) == 0);

    // Unlock is a no-op outside Alarm and clears a recoverable alarm.
    start();
    feed("$X\n$C\n$X\n");
    run(100);
    assert(strcmp(output, GRBL_OK GRBL_MSG_CHECK_ENABLED GRBL_OK) == 0);
    assert(cnc_runtime.state == STATE_CHECK_MODE);

    start();
    cnc_runtime.state = STATE_ALARM;
    planner_init_calls = 0U;
    feed("$X\n");
    run(100);
    assert(strcmp(output, GRBL_MSG_UNLOCKED) == 0);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(planner_init_calls == 1U);

    // Failed unlock synchronization becomes reset-required without losing FIFO integrity.
    start();
    cnc_runtime.state = STATE_ALARM;
    planner_init_result = false;
    feed("$X\n$X\nG0X1\n");
    run(100);
    assert(strcmp(output, GRBL_ERROR_ALARM GRBL_ERROR_ALARM GRBL_ERROR_ALARM) == 0);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(bit_istrue(cnc_runtime.alarm_flags, ALARM_RESET_REQUIRED));
    planner_init_result = true;
    feed("\x18");
    run(100);
    assert(cnc_runtime.state == STATE_IDLE);

    // Parameter reporting includes all four axes and the initial probe result.
    start();
    assert(SETTINGS_SetWorkCoordinateSystem(0, 25.4f, -50.8f, 76.2f, 101.6f));
    assert(SETTINGS_SetWorkCoordinateSystem(5, -12.7f, 0.0f, 0.0f, 0.0f));
    const float g28[AXIS_COUNT] = {2.54f, 5.08f, -7.62f, 10.16f};
    const float g30[AXIS_COUNT] = {-25.4f, 0.0f, 0.0f, 50.8f};
    assert(SETTINGS_SetG28Position(g28));
    assert(SETTINGS_SetG30Position(g30));
    SETTINGS_SetG92Offset(12.7f, -25.4f, 0.0f, 25.4f);
    assert(SETTINGS_SetToolLengthOffset(12.7f));
    feed("$#\n$G\n");
    run(200);
    const char* parameters_mm =
        "[G54:25.400,-50.800,76.200,101.600]\r\n"
        "[G55:0.000,0.000,0.000,0.000]\r\n"
        "[G56:0.000,0.000,0.000,0.000]\r\n"
        "[G57:0.000,0.000,0.000,0.000]\r\n"
        "[G58:0.000,0.000,0.000,0.000]\r\n"
        "[G59:-12.700,0.000,0.000,0.000]\r\n"
        "[G28:2.540,5.080,-7.620,10.160]\r\n"
        "[G30:-25.400,0.000,0.000,50.800]\r\n"
        "[G92:12.700,-25.400,0.000,25.400]\r\n"
        "[TLO:12.700]\r\n"
        "[PRB:0.000,0.000,0.000,0.000:0]\r\n" GRBL_OK;
    snprintf(expected, sizeof(expected), "%s%s", parameters_mm, parser_state);
    assert(strcmp(output, expected) == 0);

    // $13 changes report units without converting a rotary A axis.
    output_length = 0;
    output[0] = '\0';
    SETTINGS_GetCurrent()->report_inches = 1;
    cnc_runtime.state = STATE_ALARM;
    feed("$#\n");
    run(100);
#if A_AXIS_ROTARY
    const char* parameters_inches =
        "[G54:1.0000,-2.0000,3.0000,101.6000]\r\n"
#else
    const char* parameters_inches =
        "[G54:1.0000,-2.0000,3.0000,4.0000]\r\n"
#endif
        "[G55:0.0000,0.0000,0.0000,0.0000]\r\n"
        "[G56:0.0000,0.0000,0.0000,0.0000]\r\n"
        "[G57:0.0000,0.0000,0.0000,0.0000]\r\n"
        "[G58:0.0000,0.0000,0.0000,0.0000]\r\n"
        "[G59:-0.5000,0.0000,0.0000,0.0000]\r\n"
#if A_AXIS_ROTARY
        "[G28:0.1000,0.2000,-0.3000,10.1600]\r\n"
        "[G30:-1.0000,0.0000,0.0000,50.8000]\r\n"
        "[G92:0.5000,-1.0000,0.0000,25.4000]\r\n"
#else
        "[G28:0.1000,0.2000,-0.3000,0.4000]\r\n"
        "[G30:-1.0000,0.0000,0.0000,2.0000]\r\n"
        "[G92:0.5000,-1.0000,0.0000,1.0000]\r\n"
#endif
        "[TLO:0.5000]\r\n"
        "[PRB:0.0000,0.0000,0.0000,0.0000:0]\r\n" GRBL_OK;
    assert(strcmp(output, parameters_inches) == 0);

    // Invalid parameter data rejects the whole report without a partial listing.
    start();
    SETTINGS_GetCurrent()->wcs[WCS_COUNT - 1][AXIS_X] = NAN;
    feed("$#\n$G\n");
    run(100);
    snprintf(expected, sizeof(expected), "%s%s", GRBL_MSG_PARAMETERS_ERROR, parser_state);
    assert(strcmp(output, expected) == 0);

    // Large but finite parameters still produce a complete report.
    start();
    CNC_Settings* report_settings = SETTINGS_GetCurrent();
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        for (unsigned int wcs = 0; wcs < WCS_COUNT; wcs++)
            report_settings->wcs[wcs][axis] = -FLT_MAX;
        report_settings->g28_position[axis] = -FLT_MAX;
        report_settings->g30_position[axis] = -FLT_MAX;
    }
    report_settings->tool_length_offset = -FLT_MAX;
    SETTINGS_SetG92Offset(-FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX);
    feed("$#\n");
    run(100);
    assert(strstr(output, "[G59:") != NULL);
    assert(strstr(output, "[TLO:") != NULL);
    assert(strstr(output, "[PRB:0.000,0.000,0.000,0.000:0]\r\n" GRBL_OK) != NULL);
    assert(strstr(output, "error:") == NULL);

    // Parameter reports remain ordered when the output queue is full.
    start();
    allowance = 0;
    uint8_t full_parameter_queue[UART_OUTPUT_BUFFER_SIZE];
    memset(full_parameter_queue, 'x', sizeof(full_parameter_queue));
    assert(UART_Write(full_parameter_queue, sizeof(full_parameter_queue)));
    feed("$#\nG0X1\n");
    run(100);
    assert(output_length == 0U);
    allowance = sizeof(output) - 1U;
    run(300);
    assert(memcmp(output, full_parameter_queue, sizeof(full_parameter_queue)) == 0);
    assert(strcmp(output + sizeof(full_parameter_queue),
        "[G54:0.000,0.000,0.000,0.000]\r\n"
        "[G55:0.000,0.000,0.000,0.000]\r\n"
        "[G56:0.000,0.000,0.000,0.000]\r\n"
        "[G57:0.000,0.000,0.000,0.000]\r\n"
        "[G58:0.000,0.000,0.000,0.000]\r\n"
        "[G59:0.000,0.000,0.000,0.000]\r\n"
        "[G28:0.000,0.000,0.000,0.000]\r\n"
        "[G30:0.000,0.000,0.000,0.000]\r\n"
        "[G92:0.000,0.000,0.000,0.000]\r\n"
        "[TLO:0.000]\r\n"
        "[PRB:0.000,0.000,0.000,0.000:0]\r\n"
        GRBL_OK GRBL_OK) == 0);

    // All restore variants acknowledge before resetting and emitting the banner.
    const char* restore_commands[] = {"$RST=$\n", "$RST=#\n", "$RST=*\n"};
    for (size_t i = 0; i < sizeof(restore_commands) / sizeof(restore_commands[0]); i++) {
        start();
        feed(restore_commands[i]);
        run(100);
        assert(strcmp(output, GRBL_MSG_RESTORE GRBL_BANNER) == 0);
        assert(NVM_MockEraseCount() == 1U);
        assert(cnc_runtime.state == STATE_IDLE);
    }

    // Invalid and non-idle restore requests must not touch flash.
    start();
    feed("$RST=\n$RST=X\n$RST=$$\n$C\n$RST=*\n");
    run(200);
    assert(strcmp(output, GRBL_ERROR_INVALID GRBL_ERROR_INVALID GRBL_ERROR_INVALID
                          GRBL_MSG_CHECK_ENABLED GRBL_ERROR_IDLE) == 0);
    assert(NVM_MockEraseCount() == 0U);
    start();
    cnc_runtime.state = STATE_ALARM;
    bit_true(cnc_runtime.alarm_flags, ALARM_RESET_REQUIRED);
    feed("$RST=*\n");
    run(100);
    assert(strcmp(output, GRBL_ERROR_ALARM) == 0);
    assert(NVM_MockEraseCount() == 0U);

    start();
    cnc_runtime.state = STATE_ALARM;
    feed("$RST=#\n");
    run(100);
    assert(strcmp(output, GRBL_MSG_RESTORE GRBL_BANNER) == 0);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(NVM_MockEraseCount() == 1U);

    // A failed save reports an error without resetting or changing RAM settings.
    start();
    assert(SETTINGS_SetValue(SETTINGS_GetCurrent(), 100, 123.0f));
    NVM_MockFailErase(true);
    feed("$RST=*\n");
    run(100);
    assert(strcmp(output, GRBL_MSG_SETTINGS_ERROR) == 0);
    assert(SETTINGS_GetCurrent()->steps_per_mm[AXIS_X] == 123.0f);
    assert(cnc_runtime.state == STATE_IDLE);

    // Backpressure cannot reorder restore acknowledgement and reset or save queued input.
    start();
    allowance = 0;
    uint8_t full_restore_queue[UART_OUTPUT_BUFFER_SIZE];
    memset(full_restore_queue, 'x', sizeof(full_restore_queue));
    assert(UART_Write(full_restore_queue, sizeof(full_restore_queue)));
    feed("$RST=*\n$100=99\n");
    run(100);
    assert(output_length == 0U);
    assert(NVM_MockEraseCount() == 1U);
    allowance = sizeof(output) - 1U;
    run(300);
    assert(memcmp(output, full_restore_queue, sizeof(full_restore_queue)) == 0);
    assert(strcmp(output + sizeof(full_restore_queue), GRBL_MSG_RESTORE GRBL_BANNER) == 0);
    assert(NVM_MockEraseCount() == 1U);
    assert(SETTINGS_GetCurrent()->steps_per_mm[AXIS_X] == 80.0f);

    // An RX fault cancels a restore's deferred reset and keeps the alarm locked.
    start();
    allowance = 0;
    assert(UART_Write(full_restore_queue, sizeof(full_restore_queue)));
    feed("$RST=*\n");
    run(100);
    assert(NVM_MockEraseCount() == 1U);
    errors = UART4_RX_ERROR_FRAMING;
    run(20);
    assert(cnc_runtime.state == STATE_ALARM);
    allowance = sizeof(output) - 1U;
    run(300);
    assert(memcmp(output, full_restore_queue, sizeof(full_restore_queue)) == 0);
    assert(strcmp(output + sizeof(full_restore_queue), GRBL_MSG_RX_ERROR) == 0);
    assert(cnc_runtime.state == STATE_ALARM);
    feed("$X\n");
    run(50);
    assert(strcmp(output + sizeof(full_restore_queue),
                GRBL_MSG_RX_ERROR GRBL_ERROR_ALARM) == 0);

    // Planner synchronization failure after restoring requires a reset.
    start();
    planner_init_result = false;
    feed("$RST=*\n");
    run(100);
    assert(strcmp(output, GRBL_MSG_RESTORE GRBL_BANNER) == 0);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(bit_istrue(cnc_runtime.alarm_flags, ALARM_RESET_REQUIRED));
    planner_init_result = true;

    // Multiple ignored realtime events are all cleared together.
    start();
    feed("!~");
    run(20);
    assert(bit_isfalse(cnc_runtime.execute,
                    EXEC_FEED_HOLD | EXEC_CYCLE_START | EXEC_CYCLE_STOP));
    assert(output_length == 0U);

    // Entering and leaving check mode changes the reported exclusive state.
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

    // Outside check mode a valid move is accepted by the queue.
    start();
    feed("$G\nG0X1\n");
    run(100);
    snprintf(expected, sizeof(expected), "%s%s", parser_state, GRBL_OK);
    assert(strcmp(output, expected) == 0);

    // Check mode validates modal commands and errors without moving the machine.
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
             "error:21\r\nerror:25\r\nerror:2\r\nerror:35\r\nerror:20\r\nerror:1\r\n"
             "<Check|MPos:0.000,0.000,0.000,0.000|"
             "WCO:0.000,0.000,0.000,0.000|Bf:64,1023>\r\n"
             "ok\r\n[MSG:Disabled]\r\nok\r\n%s", parser_state, parser_state);
    assert(strcmp(output, expected) == 0);
    assert(planner_used == 0U);
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        assert(cnc_runtime.position_steps[axis] == 0);

    // Incremental and inch-mode targets remain uncalculated parser data.
    start();
    feed("$C\nG91G0X10000000\nX10000000\nX10000000\n"
         "X-10000000\nX10000000\nG90G20X1100000\nG21X1100000\n$G\n");
    run(600);
    assert(strcmp(output,
        GRBL_MSG_CHECK_ENABLED GRBL_OK GRBL_OK GRBL_OK GRBL_OK GRBL_OK GRBL_OK GRBL_OK
        "[GC:G0 G54 G17 G21 G90 G94 M5 M9 T0 F0.000 S0.000]\r\nok\r\n") == 0);
    assert(planner_used == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);

    // Modes and feed units are retained without calculating work offsets.
    start();
    cnc_runtime.position_steps[AXIS_X] = 800;
    assert(SETTINGS_SetWorkCoordinateSystem(0, 10000000.0f, 0, 0, 0));
    feed("$C\nG0X20000000\nG91X20000000\nG90X-10000000\n"
         "G91X20000000\nX10000000\nG20G1A1F10\n$G\n");
    run(600);
    assert(strcmp(output,
        GRBL_MSG_CHECK_ENABLED GRBL_OK GRBL_OK GRBL_OK GRBL_OK GRBL_OK GRBL_OK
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

    // A full output queue defers parser responses without dropping input.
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
    snprintf(expected, sizeof(expected), "%s%s", parser_state, GRBL_OK);
    assert(strcmp(output + sizeof(full_parser_queue), expected) == 0);

    // A setting is printed and remains saved after protocol reinitialization.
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

    // Pulse settings update the cached timer period only on successful saves.
    start();
    feed("$0=2\n");
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(cnc_runtime.pulse_period == 12U);
    output_length = 0;
    output[0] = '\0';
    NVM_MockFailErase(true);
    feed("$0=10\n");
    run(100);
    assert(strcmp(output, GRBL_MSG_SETTINGS_ERROR) == 0);
    assert(SETTINGS_GetCurrent()->step_pulse_time == 2U);
    assert(cnc_runtime.pulse_period == 12U);

    // An invalid timer frequency reports the error and does not save.
    start();
    TMR4_MockSetFrequency(0U);
    feed("$0=2\n");
    run(100);
    assert(strcmp(output, GRBL_MSG_TIMER_ERROR GRBL_ERROR_INVALID) == 0);
    assert(SETTINGS_GetCurrent()->step_pulse_time == 10U);
    assert(cnc_runtime.pulse_period == 62U);
    assert(NVM_MockEraseCount() == 0U);
    TMR4_MockSetFrequency(6250000U);

    // A legacy saved pulse value is reported with $$, not the startup banner.
    start();
    SETTINGS_GetCurrent()->step_pulse_time = 1U;
    assert(SETTINGS_SaveToFlash(SETTINGS_GetCurrent()));
    output_length = 0;
    output[0] = '\0';
    GCODE_Initialize();
    run(20);
    assert(strcmp(output, banner) == 0);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(cnc_runtime.pulse_period == 62U);
    output_length = 0;
    output[0] = '\0';
    feed("$$\n");
    run(100);
    assert(strstr(output, GRBL_MSG_PULSE_DEFAULTED) == output);
    assert(strstr(output, "$0=10\r\n") != NULL);

    // A timer-frequency fault is reported on request without a startup alarm.
    start();
    TMR4_MockSetFrequency(0U);
    GCODE_Initialize();
    run(20);
    assert(strcmp(output, banner) == 0);
    assert(cnc_runtime.state == STATE_IDLE);
    output_length = 0;
    output[0] = '\0';
    feed("$$\n");
    run(100);
    assert(strstr(output, GRBL_MSG_TIMER_ERROR) == output);
    TMR4_MockSetFrequency(6250000U);

    // A restored setting is reflected in the cached pulse period.
    start();
    feed("$0=2\n");
    run(100);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(cnc_runtime.pulse_period == 12U);
    output_length = 0;
    output[0] = '\0';
    feed("$RST=$\n");
    run(100);
    assert(strstr(output, GRBL_MSG_RESTORE) == output);
    assert(cnc_runtime.pulse_period == 62U);

    // Invalid setting writes are rejected and do not replace the saved value.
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

    // A storage failure reports an error and keeps the previous setting.
    start();
    NVM_MockFailErase(true);
    feed("$100=99\n$$\n");
    run(100);
    assert(strstr(output, "[MSG:Settings save failed]\r\nerror:20\r\n") == output);
    assert(strstr(output, "$100=80.000\r\n") != NULL);

    // A realtime status query inside a line does not consume the command response.
    start();
    feed("G0?X1\n");
    run(100);
    snprintf(expected, sizeof(expected), "%s%s", idle_status, GRBL_OK);
    assert(strcmp(output, expected) == 0);

    // Status formatting applies work offsets, buffer mask, and inch conversion.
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

    // Invalid steps-per-unit settings cause an explicit status error.
    start();
    SETTINGS_GetCurrent()->steps_per_mm[0] = 0.0f;
    feed("?");
    run(20);
    assert(strcmp(output, "[MSG:Status report failed]\r\n") == 0);

    // A status report waits for output space before the command response.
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
    snprintf(expected, sizeof(expected), "%s%s", idle_status, GRBL_OK);
    assert(strcmp(output + sizeof(full_status_queue), expected) == 0);

    // An overlong incoming line is rejected.
    start();
    char long_line[100];
    memset(long_line, 'A', sizeof(long_line));
    long_line[sizeof(long_line) - 2U] = '\n';
    long_line[sizeof(long_line) - 1U] = '\0';
    feed(long_line);
    run(300);
    assert(strcmp(output, "error:11\r\n") == 0);

    // A receive error while reading a setting prevents the flash write.
    start();
    feed("$100=99\n");
    run(7);
    error_during_read = true;
    run(40);
    assert(NVM_MockEraseCount() == 0);
    assert(GCODE_HasAlarm());
    assert(strcmp(output, "[MSG:RX error; reset required]\r\n") == 0);

    // A settings listing and later command wait for room in the output queue.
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
    assert(strstr(output + sizeof(full_settings_queue), GRBL_OK GRBL_OK) != NULL);

    // Receive overflow raises an alarm instead of executing a partial command.
    start();
    feed("$I\n");
    run(3);
    errors = UART4_RX_ERROR_SOFTWARE_OVERFLOW;
    run(30);
    assert(strcmp(output, "[MSG:RX error; reset required]\r\n") == 0);
    assert(GCODE_HasAlarm());
    feed("$X\n");
    run(30);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(strcmp(output, GRBL_MSG_RX_ERROR GRBL_ERROR_ALARM) == 0);

    // Framing errors enter alarm; only reset clears it and sends the banner.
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

    // Build info and the next response preserve order after output backpressure.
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
    assert(output_length == sizeof(full) + strlen(info) + strlen(GRBL_OK));
    assert(memcmp(output, full, sizeof(full)) == 0);
    assert(memcmp(output + sizeof(full), info, strlen(info)) == 0);
    assert(strcmp(output + sizeof(full) + strlen(info), GRBL_OK) == 0);

    // Sustained output backpressure leaves later command groups queued in order.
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
                                "[MSG:Disabled]\r\nok\r\nok\r\n";
    snprintf(expected, sizeof(expected), "%s%s%s%s",
            info, command_group, command_group, command_group);
    assert(memcmp(output, full, sizeof(full)) == 0);
    assert(strcmp(output + sizeof(full), expected) == 0);
    assert(UART4_ReadAvailable() == 0);
    assert(cnc_runtime.state == STATE_IDLE);

    // Reset while output is blocked discards queued commands and prevents a save.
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

    // A status request remains pending while an earlier response is blocked.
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

    // Reset during a partially transmitted banner preserves both complete banners.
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
    snprintf(expected, sizeof(expected), "%s%s", banner, banner);
    assert(strcmp(output, expected) == 0);


    // Reset enters alarm if planner synchronization fails; a later reset recovers.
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
    feed("$X\n");
    run(50);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(strcmp(output, GRBL_BANNER GRBL_ERROR_ALARM) == 0);

    planner_init_result = true;
    feed("\x18");
    run(50);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(planner_init_calls == 2U);
    assert(planner_initial_position[AXIS_X] == 10.0f);

    snprintf(expected, sizeof(expected), "%s%s%s", banner, GRBL_ERROR_ALARM, banner);
    assert(strcmp(output, expected) == 0);


    // Absolute work-coordinate motion maps to machine coordinates on X.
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
