/*
 * Full-stack motion simulation.
 *
 * The real parser, planner, coordinator, stepper, kinematics, arc and settings
 * code run against simulated Timer2/3 and Timer4. Each simulated Timer2/3 event
 * calls the real interrupt callback, so the consumer, pulse timing checks and
 * position counting are the firmware's own. Hardware pins are not modelled;
 * step pulses are observed through the position counters.
 */
#include "gcode_parser.h"
#include "motion/planner.h"
#include "motion/stepper.h"
#include "tmr_common.h"
#include "settings_nvm_mock.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

CNC_RuntimeState cnc_runtime;
uint32_t LATDSET, LATDCLR, LATFSET, LATFCLR, LATGSET, LATGCLR;
uint32_t LATBSET, LATBCLR, LATCSET, LATCCLR;

/* ---- Simulated timers ----------------------------------------------------- */

#define CORE_PER_TIMER_TICK 16U     /* 100 MHz core timer / 6.25 MHz timers */

static TMR_CALLBACK t23_callback;
static uintptr_t t23_context;
static TMR_CALLBACK t4_callback;
static uintptr_t t4_context;
static bool t23_running;
static bool t4_running;
static uint32_t t23_period;
static uint16_t t4_period;
static uint32_t core_count;
static uint64_t event_time;
static uint64_t last_pulse_time;

uint32_t TMR23_FrequencyGet(void) { return 6250000U; }
void TMR23_CallbackRegister(TMR_CALLBACK callback, uintptr_t context)
{ t23_callback = callback; t23_context = context; }
void TMR23_Start(void)
{
    t23_running = true;
    event_time = core_count;
    last_pulse_time = core_count;
}
void TMR23_Stop(void) { t23_running = false; }
bool TMR23_IsRunning(void) { return t23_running; }
/* The real interrupt takes a while to run: a step time that is shorter than this
 * has already passed by the time the timer could be reloaded. */
#define SIM_ISR_LATENCY_TICKS 120U
static unsigned int deadline_misses;

bool TMR23_PeriodSet(uint32_t period)
{
    t23_period = period;
    if (period < SIM_ISR_LATENCY_TICKS) {
        deadline_misses++;
        return false;
    }
    return true;
}
uint32_t TMR23_CounterGet(void) { return 0U; }

void TMR4_CallbackRegister(TMR_CALLBACK callback, uintptr_t context)
{ t4_callback = callback; t4_context = context; }
void TMR4_Start(void) { t4_running = true; }
void TMR4_Stop(void) { t4_running = false; }
bool TMR4_IsRunning(void) { return t4_running; }
void TMR4_PeriodSet(uint16_t period) { t4_period = period; }
uint16_t TMR4_CounterGet(void) { return 0U; }

static unsigned int core_counter(void) { return core_count; }

/* ---- UART ------------------------------------------------------------------ */

static uint8_t input[65536];
static size_t input_head, input_tail;
static char output[262144];
static size_t output_length;

int UART4_ReadAvailable(void) { return (int)(input_head - input_tail); }
uint16_t UART4_ReadFree(void) { return 1023U; }
int16_t UART4_ReadByte(void)
{
    return input_head == input_tail ? -1 : input[input_tail++];
}
uint8_t UART4_RX_ErrorsGet(void) { return 0U; }
uint8_t UART4_RX_ErrorsGetAndClear(void) { return 0U; }

bool UART4_TryWriteByte(uint8_t byte)
{
    assert(output_length + 1U < sizeof(output));
    output[output_length++] = (char)byte;
    output[output_length] = '\0';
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
            case CMD_JOG_CANCEL:
                if (cnc_runtime.state == STATE_JOG)
                    CNC_ExecuteSet(EXEC_FEED_HOLD);
                break;
            default:
                assert(input_head < sizeof(input));
                input[input_head++] = byte;
                break;
        }
    }
}

static void clear_output(void)
{
    output_length = 0U;
    output[0] = '\0';
}

static unsigned int count_text(const char* text)
{
    unsigned int count = 0U;
    for (const char* at = output; (at = strstr(at, text)) != NULL; at += strlen(text))
        count++;
    return count;
}

/* ---- Simulation ------------------------------------------------------------ */

#define TRACE_SIZE 60000U

typedef struct {
    int32_t position[AXIS_COUNT];
    uint32_t interval;              /* Timer ticks since the previous pulse. */
} trace_t;

static trace_t trace[TRACE_SIZE];
static unsigned int pulses;

/* Optional limit switch model: active beyond a position on one axis. */
static struct {
    bool enabled[AXIS_COUNT];
    int32_t threshold[AXIS_COUNT];
    bool positive[AXIS_COUNT];
} limit_model;

static void update_limits(void)
{
    uint32_t state = 0U;
    for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++) {
        if (!limit_model.enabled[axis])
            continue;
        int32_t position = cnc_runtime.position_steps[axis];
        if (limit_model.positive[axis] ? position >= limit_model.threshold[axis] :
                                         position <= limit_model.threshold[axis])
            bit_true(state, bit(axis));
    }
    cnc_runtime.limit_state = state;
}

static void timer_event(void)
{
    int32_t before[AXIS_COUNT];
    for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++)
        before[axis] = cnc_runtime.position_steps[axis];

    event_time += (uint64_t)(t23_period + 1U) * CORE_PER_TIMER_TICK;
    core_count = (uint32_t)event_time;
    t23_callback(0U, t23_context);

    bool stepped = false;
    for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++) {
        if (cnc_runtime.position_steps[axis] != before[axis]) {
            /* One pulse moves an axis by exactly one step. */
            assert(abs(cnc_runtime.position_steps[axis] - before[axis]) == 1);
            stepped = true;
        }
    }
    if (stepped) {
        assert(pulses < TRACE_SIZE);
        memcpy(trace[pulses].position, (const void*)cnc_runtime.position_steps,
               sizeof(trace[pulses].position));
        trace[pulses].interval = pulses == 0U ? 0U :
            (uint32_t)((event_time - last_pulse_time) / CORE_PER_TIMER_TICK);
        last_pulse_time = event_time;
        pulses++;
        update_limits();
    }
    if (t4_running) {
        core_count = (uint32_t)(event_time + (uint64_t)(t4_period + 1U) * CORE_PER_TIMER_TICK);
        t4_callback(0U, t4_context);
    }
}

/* One foreground pass and at most one timer event. */
static void step(void)
{
    GCODE_Tasks(100000.0);
    GCODE_ServiceMotion();
    if (t23_running)
        timer_event();
    else
        core_count += 2000U;
}

static void run(unsigned int iterations)
{
    while (iterations-- != 0U)
        step();
}

static bool quiet(void)
{
    gcode_motion_block block;
    return cnc_runtime.state == STATE_IDLE && !t23_running && !t4_running &&
           planner_buffer_count() == 0U && GCODE_CurrentMotionBlock(&block) != 0 &&
           input_head == input_tail;
}

/* Run until nothing is queued or moving for a sustained period. */
static void settle(unsigned int limit)
{
    unsigned int stable = 0U;
    while (limit-- != 0U) {
        step();
        stable = quiet() ? stable + 1U : 0U;
        if (stable >= 500U)
            return;
    }
    fprintf(stderr, "did not settle: state=%d planner=%u t23=%d pulses=%u position=(%d,%d,%d) "
            "execute=0x%x output=[%s]\n", (int)cnc_runtime.state, (unsigned int)planner_buffer_count(),
            (int)t23_running, pulses, (int)cnc_runtime.position_steps[0],
            (int)cnc_runtime.position_steps[1], (int)cnc_runtime.position_steps[2],
            (unsigned int)cnc_runtime.execute, output);
    assert(!"did not settle");
}

static void begin(void)
{
    memset(&cnc_runtime, 0, sizeof(cnc_runtime));
    memset(&limit_model, 0, sizeof(limit_model));
    memset(trace, 0, sizeof(trace));
    NVM_MockReset();
    NVM_MockSetCoreTimer(core_counter);
    t23_running = t4_running = false;
    t23_period = 0U;
    core_count = 0U;
    event_time = 0U;
    pulses = 0U;
    last_pulse_time = 0U;
    input_head = input_tail = 0U;
    clear_output();
    GCODE_Initialize();
    GCODE_StopMotion();
    STEPPER_Initialize();
    assert(GCODE_SynchronizePlanner());
    run(20);
    assert(strcmp(output, GRBL_BANNER) == 0);
    clear_output();
}

/* Gentle acceleration so stopping takes a visible distance. */
static void soften_acceleration(void)
{
    CNC_Settings* settings = SETTINGS_GetCurrent();
    settings->acceleration[AXIS_X] = 50.0f;
    settings->acceleration[AXIS_Y] = 50.0f;
}

static int32_t x_steps(void) { return cnc_runtime.position_steps[AXIS_X]; }
static int32_t y_steps(void) { return cnc_runtime.position_steps[AXIS_Y]; }
static int32_t z_steps(void) { return cnc_runtime.position_steps[AXIS_Z]; }

static void expect_clean_finish(void)
{
    assert(cnc_runtime.state == STATE_IDLE);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM | EXEC_RESET));
    assert(!t23_running && !t4_running);
    assert(strstr(output, "error") == NULL);
    assert(strstr(output, "ALARM") == NULL);
}

/* Every pulse interval is at least the pulse plus the minimum low time. */
static void expect_legal_timing(void)
{
    uint32_t minimum = STEPPER_MinimumStepInterval();
    for (unsigned int i = 1U; i < pulses; i++)
        assert(trace[i].interval >= minimum);
}

/* With gentle acceleration, speed may not jump between neighbouring steps. A
 * block that started at cruise speed straight from rest would break this. */
static void expect_smooth_velocity(void)
{
    for (unsigned int i = 2U; i < pulses; i++) {
        uint32_t a = trace[i - 1U].interval;
        uint32_t b = trace[i].interval;
        if (a > 3U * b || b > 3U * a) {
            fprintf(stderr, "velocity jump at pulse %u: interval %u -> %u\n", i, a, b);
            assert(!"velocity jump");
        }
    }
}

/* ---- Tests ----------------------------------------------------------------- */

static void test_single_move(void)
{
    begin();
    feed("G21 G90 G1 X1 F600\n");
    settle(200000);
    expect_clean_finish();
    assert(x_steps() == 80 && y_steps() == 0 && z_steps() == 0);
    assert(pulses == 80U);
    assert(strcmp(output, GRBL_OK) == 0);
    expect_legal_timing();

    /* Position feedback reports the real step count. */
    clear_output();
    feed("?");
    run(200);
    assert(strstr(output, "<Idle|MPos:1.000,0.000,0.000,0.000|") != NULL);
    puts("  single move");
}

static void test_reverse_and_multi_axis(void)
{
    begin();
    feed("G21 G90 G1 X5 Y2 F1200\nG1 X2 Y-1\nG1 Z0.5\nG1 X0 Y0 Z0\n");
    settle(600000);
    expect_clean_finish();
    assert(x_steps() == 0 && y_steps() == 0 && z_steps() == 0);
    assert(count_text("ok\r\n") == 4U);
    /* 400+160 steps out, 240+240 back on X/Y, plus Z up and down. */
    assert(pulses > 1000U);
    expect_legal_timing();
    puts("  reversal and three axes");
}

static void test_junction_blending(void)
{
    begin();
    soften_acceleration();
    feed("G21 G90 G1 X10 F600\nG1 X20\n");
    settle(600000);
    expect_clean_finish();
    assert(x_steps() == 1600 && pulses == 1600U);

    expect_smooth_velocity();

    /* Collinear blocks must not slow to a stop at the joint. */
    uint32_t slowest = 0U;
    uint32_t fastest = UINT32_MAX;
    for (unsigned int i = 780U; i < 820U; i++) {
        if (trace[i].interval > slowest) slowest = trace[i].interval;
        if (trace[i].interval < fastest) fastest = trace[i].interval;
    }
    assert(slowest < fastest * 2U);
    puts("  junction blending");
}

static void test_feed_hold_and_resume(void)
{
    begin();
    soften_acceleration();
    feed("G21 G90 G1 X20 F600\n");

    while (pulses < 400U)
        step();
    assert(cnc_runtime.state == STATE_CYCLE);
    unsigned int at_request = pulses;

    feed("!");
    for (unsigned int i = 0U; i < 200000U && !bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE); i++)
        step();
    assert(cnc_runtime.state == STATE_HOLD);
    assert(bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
    assert(!t23_running);

    /* It braked: it kept going a while, slowed down, and stopped short of the end. */
    unsigned int at_stop = pulses;
    assert(at_stop > at_request && at_stop < 1600U);
    assert(trace[at_stop - 1U].interval > 2U * trace[at_request - 1U].interval);
    assert((int32_t)at_stop == x_steps());

    /* It stays stopped and reports Hold:0. */
    size_t mark = output_length;
    feed("?");
    run(5000);
    assert(pulses == at_stop);
    assert(strstr(output + mark, "<Hold:0|") != NULL);

    /* Resuming finishes the move exactly. */
    feed("~");
    settle(600000);
    expect_clean_finish();
    assert(x_steps() == 1600 && pulses == 1600U);
    assert(count_text("ok\r\n") == 1U);
    expect_legal_timing();
    expect_smooth_velocity();
    puts("  feed hold and resume");
}

static void test_feed_hold_across_blocks(void)
{
    begin();
    soften_acceleration();
    feed("G21 G90 G1 X10 F600\nG1 X20\n");

    /* Request the hold close enough to the joint that braking crosses it. */
    while (pulses < 790U)
        step();
    feed("!");
    for (unsigned int i = 0U; i < 400000U && !bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE); i++)
        step();
    assert(cnc_runtime.state == STATE_HOLD);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
    assert(pulses > 800U && pulses < 1600U);

    feed("~");
    settle(600000);
    expect_clean_finish();
    assert(x_steps() == 1600 && pulses == 1600U);
    assert(count_text("ok\r\n") == 2U);
    expect_smooth_velocity();
    puts("  feed hold across a block boundary");
}

static void test_hold_on_a_corner_path(void)
{
    begin();
    soften_acceleration();
    feed("G21 G90 G1 X5 F600\nG1 X5 Y5\nG1 X0 Y5\n");

    while (pulses < 300U)
        step();
    feed("!");
    for (unsigned int i = 0U; i < 400000U && !bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE); i++)
        step();
    assert(cnc_runtime.state == STATE_HOLD);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));

    feed("~");
    settle(800000);
    expect_clean_finish();
    assert(x_steps() == 0 && y_steps() == 400);
    expect_legal_timing();
    expect_smooth_velocity();
    puts("  hold and resume on a cornered path");
}

static void test_reset_during_motion(void)
{
    begin();
    feed("G21 G90 G1 X20 F600\n");
    while (pulses < 300U)
        step();
    unsigned int at_reset = pulses;

    feed("\x18");
    run(200);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!t23_running);
    assert(pulses <= at_reset + 2U);
    assert(strstr(output, "Grbl 1.1h") != NULL);
    puts("  reset during motion");
}

static void test_long_stream_without_underrun(void)
{
    begin();
    char line[64];
    feed("G21 G90 G1 F1500\n");
    for (unsigned int i = 1U; i <= 150U; i++) {
        snprintf(line, sizeof(line), "G1 X%.3f Y%.3f\n", i * 0.2, (i % 2U) * 0.15);
        feed(line);
    }
    settle(3000000);
    expect_clean_finish();
    assert(x_steps() == 150 * 16);
    assert(count_text("ok\r\n") == 151U);
    puts("  long stream without underrun");
}

static void test_jog_and_cancel(void)
{
    begin();
    feed("$J=G91 X2 F600\n");
    while (cnc_runtime.state != STATE_JOG)
        step();
    settle(300000);
    expect_clean_finish();
    assert(x_steps() == 160);
    assert(strcmp(output, GRBL_OK) == 0);

    /* Cancelling a long jog brakes, discards the rest, and reports Idle. */
    clear_output();
    soften_acceleration();
    feed("$J=G91 X30 F600\n");
    while (pulses < 160U + 300U)
        step();
    assert(cnc_runtime.state == STATE_JOG);
    feed("\x85");
    for (unsigned int i = 0U; i < 300000U && cnc_runtime.state != STATE_IDLE; i++)
        step();
    assert(cnc_runtime.state == STATE_IDLE);
    assert(!t23_running && bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
    assert(x_steps() > 160 + 300 && x_steps() < 160 + 30 * 80);

    /* The planner restarted from the true position: an absolute move lands exactly. */
    int32_t stopped_at = x_steps();
    clear_output();
    feed("G90 G1 X5 F600\n");
    settle(300000);
    expect_clean_finish();
    assert(x_steps() == 400);
    assert(stopped_at != 400);
    puts("  jog and jog cancel");
}

static void test_homing(void)
{
    begin();
    CNC_Settings* settings = SETTINGS_GetCurrent();
    settings->homing_enable = (uint8_t)(bit(AXIS_Z) | bit(AXIS_X));

    limit_model.enabled[AXIS_Z] = true;
    limit_model.positive[AXIS_Z] = true;
    limit_model.threshold[AXIS_Z] = 3200 * 5;       /* Z switch at +5 mm. */
    limit_model.enabled[AXIS_X] = true;
    limit_model.positive[AXIS_X] = true;
    limit_model.threshold[AXIS_X] = 80 * 20;        /* X switch at +20 mm. */

    feed("$H\n");
    unsigned int guard = 0U;
    while (cnc_runtime.state != STATE_HOMING && guard++ < 100000U)
        step();
    assert(cnc_runtime.state == STATE_HOMING);
    settle(3000000);
    expect_clean_finish();
    assert(strcmp(output, GRBL_OK) == 0);
    assert(cnc_runtime.position_referenced);
    /* Just off each switch by the pull-off distance, Z first then X. */
    assert(z_steps() == -(int32_t)lround(2.0 * 3200.0));
    assert(x_steps() == -(int32_t)lround(2.0 * 80.0));
    assert(y_steps() == 0);

    /* Homing in the negative direction ($23) reports the far end of travel. */
    begin();
    settings = SETTINGS_GetCurrent();
    settings->homing_enable = bit(AXIS_X);
    settings->homing_dir_mask = bit(AXIS_X);
    limit_model.enabled[AXIS_X] = true;
    limit_model.positive[AXIS_X] = false;
    limit_model.threshold[AXIS_X] = -80 * 30;
    feed("$H\n");
    settle(3000000);
    expect_clean_finish();
    assert(x_steps() == (int32_t)lround((-300.0 + 2.0) * 80.0));
    puts("  homing");
}

static void test_homing_wait(void)
{
    const uint32_t debounce_ms = 25U;
    const uint32_t debounce_ticks = debounce_ms * (CORE_TIMER_FREQUENCY / 1000U);

    for (unsigned int pass = 0U; pass < 2U; pass++) {
        begin();
        CNC_Settings* settings = SETTINGS_GetCurrent();
        settings->homing_enable = bit(AXIS_X);
        settings->homing_debounce = pass == 0U ? debounce_ms : 0U;
        limit_model.enabled[AXIS_X] = true;
        limit_model.positive[AXIS_X] = true;
        limit_model.threshold[AXIS_X] = 80 * 5;

        feed("$H\n");
        for (unsigned int phase = 0U; phase < 4U; phase++) {
            unsigned int guard = 300000U;
            while (!t23_running && guard-- != 0U) {
                assert(cnc_runtime.state != STATE_ALARM);
                step();
            }
            assert(t23_running);

            guard = 300000U;
            while (t23_running && guard-- != 0U)
                step();
            assert(!t23_running);
            assert(cnc_runtime.state == STATE_HOMING);
            uint32_t stopped = core_count;

            if (pass == 0U && phase == 1U)
                bit_true(cnc_runtime.limit_state, bit(AXIS_X));
            if (pass == 0U && phase == 0U)
                feed("?");

            guard = 300000U;
            while (!t23_running && cnc_runtime.state == STATE_HOMING &&
                   guard-- != 0U) {
                if (pass == 0U && phase == 1U &&
                    (uint32_t)(core_count - stopped) >= debounce_ticks / 2U)
                    bit_false(cnc_runtime.limit_state, bit(AXIS_X));
                step();
            }

            uint32_t waited = core_count - stopped;
            if (pass == 0U)
                assert(waited >= debounce_ticks);
            else
                assert(waited < debounce_ticks);
            assert(cnc_runtime.state != STATE_ALARM);
            if (phase < 3U)
                assert(t23_running);
            else
                assert(cnc_runtime.state == STATE_IDLE);
        }

        if (pass == 0U)
            assert(strstr(output, "<Home") != NULL);
        expect_clean_finish();
        assert(cnc_runtime.position_referenced);
    }
    puts("  homing settle waits");
}

static void test_homing_failure(void)
{
    begin();
    SETTINGS_GetCurrent()->homing_enable = bit(AXIS_X);    /* No switch is ever hit. */
    feed("$H\n");
    for (unsigned int i = 0U; i < 3000000U && cnc_runtime.state != STATE_ALARM; i++)
        step();
    run(200);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(strstr(output, "ALARM:9") != NULL);
    assert(!t23_running);
    assert(!cnc_runtime.position_referenced);
    puts("  homing failure alarm");
}

static void test_work_coordinates(void)
{
    begin();
    feed("G21 G90 G1 X3 F1200\n");
    settle(300000);

    /* G10 L20 makes the current point X10 in G54; later moves honour it. */
    feed("G10 L20 P1 X10\nG1 X12\n");
    settle(300000);
    expect_clean_finish();
    assert(x_steps() == 80 * 5);
    float x, y, z, a;
    assert(SETTINGS_GetWorkCoordinateSystem(0, &x, &y, &z, &a));
    assert(fabsf(x - (-7.0f)) < 0.0001f);

    /* The offset reached flash once motion had stopped. */
    CNC_Settings persisted;
    assert(SETTINGS_LoadFromFlash(&persisted));
    assert(fabsf(persisted.wcs[0][AXIS_X] - (-7.0f)) < 0.0001f);

    /* G92 shifts the work position without moving. */
    clear_output();
    feed("G92 X0\n?");
    run(500);
    assert(strstr(output, "|WCO:") != NULL);
    feed("G1 X1\n");
    settle(300000);
    expect_clean_finish();
    assert(x_steps() == 80 * 5 + 80);
    feed("G92.1\nG1 X0\n");
    settle(300000);
    expect_clean_finish();
    assert(x_steps() == -7 * 80);

    /* Tool length offset raises Z targets. */
    begin();
    feed("G21 G90 G43.1 Z1.5\nG1 Z0 F100\n");
    settle(600000);
    expect_clean_finish();
    assert(z_steps() == (int32_t)lround(1.5 * 3200.0));
    feed("G49\nG1 Z0\n");
    settle(600000);
    assert(z_steps() == 0);
    puts("  work coordinates, G92 and tool length");
}

static void test_g28_g30(void)
{
    begin();
    feed("G21 G90 G1 X4 Y2 F1200\nG28.1\nG1 X10 Y10\nG30.1\nG1 X0 Y0\n");
    settle(600000);
    expect_clean_finish();

    CNC_Settings persisted;
    assert(SETTINGS_LoadFromFlash(&persisted));
    assert(fabsf(persisted.g28_position[AXIS_X] - 4.0f) < 0.001f);
    assert(fabsf(persisted.g30_position[AXIS_Y] - 10.0f) < 0.001f);

    feed("G28\n");
    settle(600000);
    assert(x_steps() == 4 * 80 && y_steps() == 2 * 80);

    /* G30 with an intermediate point travels there first, then to the stored position. */
    feed("G30 X1 Y1\n");
    settle(600000);
    expect_clean_finish();
    assert(x_steps() == 10 * 80 && y_steps() == 10 * 80);
    puts("  G28/G30 stored positions");
}

/* Largest distance of any pulse position from the circle, in millimetres. */
static double worst_radius_error(double cx, double cy, double radius,
                                 unsigned int first, unsigned int last)
{
    double worst = 0.0;
    for (unsigned int i = first; i < last; i++) {
        double x = trace[i].position[AXIS_X] / 80.0 - cx;
        double y = trace[i].position[AXIS_Y] / 80.0 - cy;
        double error = fabs(hypot(x, y) - radius);
        if (error > worst)
            worst = error;
    }
    return worst;
}

static void test_arcs(void)
{
    /* G3 semicircle, counter-clockwise, passes below the chord. */
    begin();
    feed("G21 G90 G17 G3 X10 Y0 I5 J0 F1200\n");
    settle(600000);
    expect_clean_finish();
    assert(x_steps() == 800 && y_steps() == 0);
    assert(worst_radius_error(5.0, 0.0, 5.0, 0U, pulses) < 0.03);
    int32_t lowest = 0;
    for (unsigned int i = 0U; i < pulses; i++)
        if (trace[i].position[AXIS_Y] < lowest)
            lowest = trace[i].position[AXIS_Y];
    assert(lowest <= -395);
    assert(strcmp(output, GRBL_OK) == 0);

    /* G2 is the other way round. */
    begin();
    feed("G21 G90 G17 G2 X10 Y0 I5 J0 F1200\n");
    settle(600000);
    expect_clean_finish();
    int32_t highest = 0;
    for (unsigned int i = 0U; i < pulses; i++)
        if (trace[i].position[AXIS_Y] > highest)
            highest = trace[i].position[AXIS_Y];
    assert(highest >= 395);

    /* A full circle returns to its start. */
    begin();
    feed("G21 G90 G17 G2 X0 Y0 I5 J0 F1500\n");
    settle(900000);
    expect_clean_finish();
    assert(x_steps() == 0 && y_steps() == 0);
    assert(pulses > 2000U);
    assert(worst_radius_error(5.0, 0.0, 5.0, 0U, pulses) < 0.03);

    /* Radius mode. */
    begin();
    feed("G21 G90 G17 G2 X10 Y0 R5.5 F1200\n");
    settle(600000);
    expect_clean_finish();
    assert(x_steps() == 800 && y_steps() == 0);
    assert(worst_radius_error(5.0, -sqrt(5.5 * 5.5 - 25.0), 5.5, 0U, pulses) < 0.05);

    /* A helix rises steadily while it turns. */
    begin();
    feed("G21 G90 G17 G2 X10 Y0 Z1 I5 J0 F1200\n");
    settle(900000);
    expect_clean_finish();
    assert(x_steps() == 800 && y_steps() == 0 && z_steps() == 3200);
    int32_t previous_z = 0;
    for (unsigned int i = 0U; i < pulses; i++) {
        assert(trace[i].position[AXIS_Z] >= previous_z);
        previous_z = trace[i].position[AXIS_Z];
    }

    /* Incremental arcs and the other planes. */
    begin();
    feed("G21 G91 G18 G3 X10 Z0 I5 K0 F1200\n");
    settle(900000);
    expect_clean_finish();
    assert(x_steps() == 800 && z_steps() == 0);

    /* An impossible arc is refused and nothing moves. */
    begin();
    feed("G21 G90 G17 G2 X10 Y0 I1 J0 F1200\n");
    settle(100000);
    assert(strcmp(output, GRBL_ERROR_INVALID_TARGET) == 0);
    assert(pulses == 0U && cnc_runtime.state == STATE_IDLE);

    /* A modal-only line while an arc mode is active does not start an arc. */
    clear_output();
    feed("G21 G90 G17 G2 X2 Y0 I1 J0 F600\nG90\n");
    settle(300000);
    expect_clean_finish();
    assert(count_text("ok\r\n") == 2U);
    puts("  arcs");
}

static void test_hold_during_arc(void)
{
    begin();
    soften_acceleration();
    feed("G21 G90 G17 G2 X0 Y0 I5 J0 F1200\n");
    while (pulses < 700U)
        step();
    feed("!");
    for (unsigned int i = 0U; i < 600000U && !bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE); i++)
        step();
    assert(cnc_runtime.state == STATE_HOLD);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
    feed("~");
    settle(1500000);
    expect_clean_finish();
    assert(x_steps() == 0 && y_steps() == 0);
    assert(worst_radius_error(5.0, 0.0, 5.0, 0U, pulses) < 0.03);
    expect_smooth_velocity();
    puts("  hold and resume in an arc");
}

static void test_hold_early_in_a_collinear_pair(void)
{
    /* Stopping inside the first block must make the second start from rest, not
     * at the speed look-ahead originally planned for the joint. */
    begin();
    soften_acceleration();
    feed("G21 G90 G1 X10 F600\nG1 X20\n");
    while (pulses < 300U)
        step();
    feed("!");
    for (unsigned int i = 0U; i < 400000U && !bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE); i++)
        step();
    assert(cnc_runtime.state == STATE_HOLD);
    assert(pulses < 800U);

    feed("~");
    settle(900000);
    expect_clean_finish();
    assert(x_steps() == 1600 && pulses == 1600U);
    assert(count_text("ok\r\n") == 2U);
    expect_smooth_velocity();
    puts("  hold early in a collinear pair");
}

static void test_queue_while_held_and_reset_in_hold(void)
{
    /* Lines are still accepted during a hold and run after the resume. */
    begin();
    soften_acceleration();
    feed("G21 G90 G1 X10 F600\n");
    while (pulses < 300U)
        step();
    feed("!");
    for (unsigned int i = 0U; i < 400000U && !bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE); i++)
        step();
    assert(cnc_runtime.state == STATE_HOLD);
    unsigned int held_at = pulses;

    feed("G1 X20\n");
    run(5000);
    assert(pulses == held_at && cnc_runtime.state == STATE_HOLD);
    assert(count_text("ok\r\n") == 2U);

    feed("~");
    settle(900000);
    expect_clean_finish();
    assert(x_steps() == 1600 && pulses == 1600U);
    expect_smooth_velocity();

    /* A reset while held abandons the job and reports an alarm. */
    begin();
    soften_acceleration();
    feed("G21 G90 G1 X10 F600\n");
    while (pulses < 300U)
        step();
    feed("!");
    for (unsigned int i = 0U; i < 400000U && !bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE); i++)
        step();
    feed("\x18");
    run(200);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(strstr(output, "Grbl 1.1h") != NULL);
    assert(strstr(output, "ALARM:3") != NULL);
    puts("  queueing and reset while held");
}

static void test_hard_limit_during_motion(void)
{
    begin();
    cnc_runtime.limit_config = LIMIT_CONFIG_HARD;
    feed("G21 G90 G1 X20 F600\n");
    while (pulses < 300U)
        step();
    unsigned int at_trip = pulses;

    /* X switch closes (inputs read low when active). */
    CNC_SampleLimits(LIMIT_AXIS_MASK & ~bit(AXIS_X));
    run(300);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!t23_running);
    assert(pulses <= at_trip + 2U);
    assert(strstr(output, "ALARM:1") != NULL);

    /* Nothing runs until a reset, even if more is sent. */
    unsigned int stopped_at = pulses;
    feed("G1 X30\n");
    run(3000);
    assert(pulses == stopped_at && !t23_running);
    puts("  hard limit during motion");
}

static void test_step_fault_is_reported(void)
{
    /* A fault raised in the step interrupt says which check failed. */
    begin();
    feed("G21 G90 G1 X20 F600\n");
    while (pulses < 100U)
        step();
    CNC_StepFault(CNC_FAULT_DEADLINE, 1234U);
    run(200);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!t23_running);
    assert(strstr(output, "[MSG:Stepper fault 4 detail 1234]") != NULL);
    assert(cnc_runtime.fault == CNC_FAULT_NONE);

    /* During the alarm settings can be read and changed, but motion is locked out. */
    size_t mark = output_length;
    feed("$$\n");
    run(2000);
    assert(strstr(output + mark, "$100=") != NULL);
    mark = output_length;
    feed("$100=160\n");
    run(500);
    assert(strstr(output + mark, GRBL_OK) != NULL);
    assert(SETTINGS_GetCurrent()->steps_per_mm[AXIS_X] == 160.0f);
    mark = output_length;
    feed("G1 X1\n$J=G91 X1 F100\n$X\n");
    run(500);
    assert(count_text(GRBL_ERROR_ALARM) == 3U);

    /* A reset clears it and motion works again. */
    feed("\x18");
    run(200);
    assert(cnc_runtime.state == STATE_IDLE);
    feed("G91 G1 X1 F600\n");
    settle(300000);
    assert(cnc_runtime.state == STATE_IDLE && x_steps() > 0);

    /* Only the first fault is kept. */
    begin();
    CNC_StepFault(CNC_FAULT_UNDERRUN, 7U);
    CNC_StepFault(CNC_FAULT_LOW_TIME, 9U);
    run(200);
    assert(strstr(output, "[MSG:Stepper fault 1 detail 7]") != NULL);
    assert(strstr(output, "fault 3") == NULL);
    puts("  step fault reporting");
}

static void test_belt_machine_settings(void)
{
    /* GT2 belt, 20-tooth pulley, 1/32 microstepping: 160 steps/mm. */
    const float rates[] = {3000.0f, 5000.0f};
    const float accelerations[] = {200.0f, 100.0f, 5000.0f};
    for (unsigned int r = 0U; r < 2U; r++) {
        for (unsigned int a = 0U; a < 3U; a++) {
            begin();
            CNC_Settings* settings = SETTINGS_GetCurrent();
            settings->steps_per_mm[AXIS_X] = settings->steps_per_mm[AXIS_Y] = 160.0f;
            settings->max_rate[AXIS_X] = settings->max_rate[AXIS_Y] = rates[r];
            settings->acceleration[AXIS_X] = settings->acceleration[AXIS_Y] = accelerations[a];

            feed("G0 X10\n");
            settle(900000);
            if (cnc_runtime.state != STATE_IDLE || x_steps() != 1600) {
                fprintf(stderr, "G0 X10 failed: rate %.0f accel %.0f pulses %u x %d\n",
                        rates[r], accelerations[a], pulses, (int)x_steps());
            }
            expect_clean_finish();
            assert(x_steps() == 1600 && pulses == 1600U);

            feed("$J=G21G91X10F100502\n");
            settle(900000);
            expect_clean_finish();
            assert(x_steps() == 3200);
            expect_legal_timing();
        }
    }
    puts("  belt machine settings");
}

static void test_default_settings_rapid(void)
{
    /* Exactly the settings read back from the machine: 80 steps/mm, 5000 mm/min,
     * 5000 mm/s^2, a 10 mm rapid and a jog at a feed above the maximum rate. */
    begin();
    feed("G0 X10\n");
    settle(900000);
    if (cnc_runtime.state != STATE_IDLE || x_steps() != 800)
        fprintf(stderr, "default G0 X10 failed: pulses %u x %d output [%s]\n",
                pulses, (int)x_steps(), output);
    expect_clean_finish();
    assert(x_steps() == 800 && pulses == 800U);
    expect_legal_timing();

    feed("$J=G21G91X10F100502\n");
    settle(900000);
    expect_clean_finish();
    assert(x_steps() == 1600);
    puts("  default-settings rapid and jog");
}

int main(void)
{
    puts("Motion simulation");
    test_default_settings_rapid();
    test_belt_machine_settings();
    test_step_fault_is_reported();
    test_single_move();
    test_reverse_and_multi_axis();
    test_junction_blending();
    test_feed_hold_and_resume();
    test_feed_hold_across_blocks();
    test_hold_early_in_a_collinear_pair();
    test_hold_on_a_corner_path();
    test_queue_while_held_and_reset_in_hold();
    test_reset_during_motion();
    test_hard_limit_during_motion();
    test_long_stream_without_underrun();
    test_jog_and_cancel();
    test_homing();
    test_homing_wait();
    test_homing_failure();
    test_work_coordinates();
    test_g28_g30();
    test_arcs();
    test_hold_during_arc();
    puts("Motion simulation passed");
    return 0;
}
