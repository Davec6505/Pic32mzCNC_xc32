#include "stepper.h"
#include "kinematics.h"
#include "tmr_common.h"
#include "settings.h"
#include "coretimer.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

/*
 * Host-side mocks: these record timer calls, register writes, and core-timer
 * counts so the tests can exercise callbacks without PIC32 hardware.
 * The mocked LAT registers record writes; they do not model physical pins.
 */
static TMR_CALLBACK tmr23_callback;
static uintptr_t tmr23_context;
static TMR_CALLBACK tmr4_callback;
static uintptr_t tmr4_context;


uint32_t TMR23_FrequencyGet(void)
{
    return 6250000U;
}

void TMR23_CallbackRegister(TMR_CALLBACK callback_fn, uintptr_t context)
{
    tmr23_callback = callback_fn;
    tmr23_context = context;
}

void TMR4_CallbackRegister(TMR_CALLBACK callback_fn, uintptr_t context)
{
    tmr4_callback = callback_fn;
    tmr4_context = context;
}

uint32_t TMR4_FrequencyGet(void)
{
    return 6250000U;
}

uint32_t LATDSET, LATDCLR, LATFSET, LATFCLR, LATGSET, LATGCLR;
uint32_t LATBSET, LATBCLR, LATCSET, LATCCLR;
CNC_RuntimeState cnc_runtime;
static uint32_t tmr23_period;
static bool tmr23_period_success = true;
static uint32_t tmr23_stop_count;
static uint32_t tmr4_start_count;
static uint32_t tmr4_stop_count;
static bool tmr23_running;
static uint16_t tmr4_period;
static CNC_Settings settings;
static uint32_t core_timer_count;
static bool tmr4_preempt_stop;
static bool tmr4_preempt_start;

uint32_t CORETIMER_CounterGet(void)
{
    return core_timer_count;
}

CNC_Settings* SETTINGS_GetCurrent(void)
{
    return &settings;
}

bool TMR23_PeriodSet(uint32_t period)
{
    tmr23_period = period;
    return tmr23_period_success;
}

void TMR23_Stop(void)
{
    /* Simulate Timer4 interrupting Timer3 just before the timer stops. */
    if (tmr4_preempt_stop && tmr4_start_count != tmr4_stop_count) {
        tmr4_preempt_stop = false;
        tmr4_callback(0U, tmr4_context);
    }

    tmr23_running = false;
    tmr23_stop_count++;
}

void TMR4_Start(void)
{
    tmr4_start_count++;
    if (tmr4_preempt_start) {
        tmr4_preempt_start = false;
        tmr4_callback(0U, tmr4_context);
    }
}

void TMR4_Stop(void)
{
    tmr4_stop_count++;
}
void TMR23_Start(void)
{
    tmr23_running = true;
}

bool TMR23_IsRunning(void)
{
    return tmr23_running;
}

void TMR4_PeriodSet(uint16_t period)
{
    tmr4_period = period;
}

uint16_t TMR4_CounterGet(void)
{
    return 0U;
}

uint32_t TMR23_CounterGet(void)
{
    return 0U;
}

bool TMR4_IsRunning(void)
{
    return tmr4_start_count != tmr4_stop_count;
}

static void verify_segment_replay(const step_segment_t* segment,
                                  const segment_buffer_t* buffer,
                                  stepper_interpolation_t* expected,
                                  uint64_t* elapsed_ticks,
                                  uint32_t axis_steps[AXIS_COUNT])
{
    stepper_segment_cursor_t cursor;
    assert(STEPPER_QueueSegmentBegin(buffer, &cursor) == STEPPER_QUEUE_READY);
    assert(cursor.segment == segment);
    assert(expected->completed == segment->interpolation.completed);
    uint32_t elapsed = 0U;
    uint32_t count = 0U;
    for (;;) {
        uint32_t ticks = 123U;
        uint8_t axes = 123U;
        stepper_segment_result_t result = STEPPER_SegmentNext(&cursor, &ticks, &axes);
        if (result == STEPPER_SEGMENT_COMPLETE) {
            assert(ticks == 123U && axes == 123U);
            break;
        }
        assert(result == STEPPER_SEGMENT_STEP || result == STEPPER_SEGMENT_WAIT);
        assert(ticks > 0U && ticks <= segment->duration_ticks - elapsed);
        elapsed += ticks;
        if (result == STEPPER_SEGMENT_STEP) {
            uint8_t expected_axes;
            assert(count < segment->total_steps);
            assert(ticks == segment->step_delays[count]);
            assert(STEPPER_InterpolationNext(expected, &expected_axes) ==
                   STEPPER_INTERPOLATION_STEP);
            assert(axes == expected_axes);
            for (unsigned int i = 0U; i < AXIS_COUNT; i++) {
                if (bit_istrue(axes, bit(i)))
                    axis_steps[i]++;
            }
            count++;
        } else {
            assert(axes == 0U && count == segment->total_steps);
        }
    }
    assert(count == segment->total_steps);
    assert(elapsed == segment->duration_ticks);
    *elapsed_ticks += elapsed;
}

int main(void)
{
    /*
     * Test sections, in order:
     * 1. Move preparation, pulse callbacks, and position counting.
     * 2. Invalid moves and AVR446 ramp behavior.
     * 3. Direction outputs, timer periods, and overlapping pulses.
     * 4. STEP-low timing, timer rollover, and first-pulse timing.
     * 5. Startup rejection cases and pulse-width timing boundaries.
     * 6. Feed hold, completion notification, and reset priority.
     * 7. Resume preparation and the remaining interpolated path.
     *
     * The tests share mock state and run in this order.
     */
    const E_AXIS axis[AXIS_COUNT] = {AXIS_X, AXIS_Y, AXIS_Z, AXIS_A};
    const int32_t axis_steps[AXIS_COUNT] = {10, -5, 3, 0};

    /* Prepared segments are bounded to 10 ms and passed in FIFO order. */
    segment_buffer_t buffer;
    step_segment_t segment = {0};
    const step_segment_t* received = &segment;
    uint8_t count = 99U;
    assert(!segment_buffer_init(NULL));
    assert(segment_buffer_init(&buffer));
    assert(!segment_buffer_count(NULL, &count));
    assert(!segment_buffer_count(&buffer, NULL));
    assert(count == 99U);
    assert(segment_buffer_count(&buffer, &count) && count == 0U);
    assert(!segment_buffer_peek(NULL, &received));
    assert(!segment_buffer_peek(&buffer, NULL));
    assert(!segment_buffer_peek(&buffer, &received));
    assert(received == &segment);
    assert(!segment_buffer_dequeue(NULL));
    assert(!segment_buffer_dequeue(&buffer));
    stepper_segment_cursor_t queue_cursor = {0};
    queue_cursor.elapsed_ticks = 99U;
    assert(STEPPER_QueueSegmentBegin(&buffer, &queue_cursor) == STEPPER_QUEUE_EMPTY);
    assert(queue_cursor.elapsed_ticks == 99U);
    assert(STEPPER_QueueSegmentBegin(NULL, &queue_cursor) == STEPPER_QUEUE_ERROR);
    assert(STEPPER_QueueSegmentBegin(&buffer, NULL) == STEPPER_QUEUE_ERROR);
    assert(!segment_buffer_enqueue(NULL, &segment));
    assert(!segment_buffer_enqueue(&buffer, NULL));
    assert(!segment_buffer_enqueue(&buffer, &segment));
    segment.timer_frequency = 12500000U;
    segment.duration_ticks = 100000U;
    assert(!segment_buffer_enqueue(&buffer, &segment));
    segment.timer_frequency = 6250000U;
    segment.duration_ticks = 62501U;
    assert(!segment_buffer_enqueue(&buffer, &segment));
    assert(segment_buffer_count(&buffer, &count) && count == 0U);

    segment.duration_ticks = 62500U;
    segment.total_steps = SEGMENT_STEP_CAPACITY + 1U;
    assert(!segment_buffer_enqueue(&buffer, &segment));
    assert(segment_buffer_count(&buffer, &count) && count == 0U);
    stepper_move_t queue_move;
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){1, 0, 0, 0},
        10.0, 100.0, 6250000U, &queue_move));
    uint32_t queue_remaining = (uint32_t)queue_move.ramp.step_delay;
    assert(STEPPER_PrepareSegment(&queue_move, &queue_remaining, &segment));
    assert(segment.total_steps == 0U && segment.duration_ticks == 62500U);
    segment.direction[AXIS_A] = -1;
    for (uint32_t i = 0U; i < SEGMENT_BUFFER_SIZE - 1U; i++) {
        segment.remaining_delay = i + 70000U;
        segment.ramp.step_count = i + 30U;
        segment.step_delays[0] = i + 100U;
        segment.step_delays[SEGMENT_STEP_CAPACITY - 1U] = i + 200U;
        assert(segment_buffer_enqueue(&buffer, &segment));
    }
    assert(segment_buffer_count(&buffer, &count) && count == 5U);
    assert(segment_buffer_peek(&buffer, &received));
    assert(!segment_buffer_enqueue(&buffer, &segment));
    for (uint32_t i = 0U; i < 3U; i++) {
        assert(segment_buffer_peek(&buffer, &received));
        assert(received->total_steps == 0U);
        assert(received->remaining_delay == i + 70000U);
        assert(received->interpolation.completed == 0U);
        assert(received->ramp.step_count == i + 30U);
        assert(received->direction[AXIS_A] == -1);
        assert(received->duration_ticks == 62500U);
        assert(received->step_delays[0] == i + 100U);
        assert(received->step_delays[SEGMENT_STEP_CAPACITY - 1U] == i + 200U);
        assert(STEPPER_QueueSegmentBegin(&buffer, &queue_cursor) == STEPPER_QUEUE_READY);
        assert(queue_cursor.segment == received);
        uint32_t ticks;
        uint8_t axes;
        assert(STEPPER_SegmentNext(&queue_cursor, &ticks, &axes) == STEPPER_SEGMENT_WAIT);
        assert(ticks == 62500U && axes == 0U);
        assert(STEPPER_SegmentNext(&queue_cursor, &ticks, &axes) == STEPPER_SEGMENT_COMPLETE);
        assert(segment_buffer_dequeue(&buffer));
    }
    for (uint32_t i = 5U; i < 8U; i++) {
        segment.ramp.step_count = i + 30U;
        segment.step_delays[0] = i + 100U;
        segment.step_delays[SEGMENT_STEP_CAPACITY - 1U] = i + 200U;
        assert(segment_buffer_enqueue(&buffer, &segment));
    }
    for (uint32_t i = 3U; i < 8U; i++) {
        assert(segment_buffer_peek(&buffer, &received));
        assert(received->total_steps == 0U);
        assert(received->ramp.step_count == i + 30U);
        assert(received->step_delays[0] == i + 100U);
        assert(received->step_delays[SEGMENT_STEP_CAPACITY - 1U] == i + 200U);
        assert(segment_buffer_dequeue(&buffer));
    }
    assert(segment_buffer_count(&buffer, &count) && count == 0U);
    assert(!segment_buffer_dequeue(&buffer));
    buffer.read_index = SEGMENT_BUFFER_SIZE;
    count = 99U;
    assert(!segment_buffer_count(&buffer, &count));
    assert(count == 99U);
    assert(!segment_buffer_enqueue(&buffer, &segment));
    assert(!segment_buffer_peek(&buffer, &received));
    assert(!segment_buffer_dequeue(&buffer));
    assert(STEPPER_QueueSegmentBegin(&buffer, &queue_cursor) == STEPPER_QUEUE_ERROR);
    assert(segment_buffer_init(&buffer));

    /* Segment preparation preserves the existing AVR446 pulse timing. */
    stepper_move_t prepared;
    stepper_move_t expected;
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, -100, 60, 0},
        1000.0, 10000.0, 6250000U, &prepared));
    expected = prepared;
    uint64_t expected_ticks = 0U;
    for (uint32_t i = 0U; i < expected.interpolation.master_steps; i++) {
        expected_ticks += (uint32_t)expected.ramp.step_delay;
        expected.ramp.step_count++;
        assert(STEPPER_AdvanceRamp(&expected.ramp));
    }
    assert(expected.ramp.state == STOP);

    expected = prepared;
    uint32_t remaining_delay = (uint32_t)prepared.ramp.step_delay;
    uint32_t expected_remaining = remaining_delay;
    uint64_t segment_ticks = 0U;
    uint32_t segment_steps = 0U;
    uint32_t segment_count = 0U;
    uint32_t segment_axis_steps[AXIS_COUNT] = {0};
    stepper_interpolation_t replay = prepared.interpolation;
    uint64_t replay_ticks = 0U;
    uint32_t replay_axis_steps[AXIS_COUNT] = {0};
    while (prepared.interpolation.completed < prepared.interpolation.master_steps) {
        assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
        assert(++segment_count < 10000U);
        assert(segment.duration_ticks > 0U && segment.duration_ticks <= 62500U);
        assert(segment.timer_frequency == 6250000U);
        assert(segment.direction[AXIS_Y] == -1);
        assert(segment.remaining_delay == expected_remaining);
        assert(segment.interpolation.completed == expected.interpolation.completed);
        assert(segment.ramp.state == expected.ramp.state);
        assert(segment.ramp.step_count == expected.ramp.step_count);
        assert(segment.ramp.step_delay == expected.ramp.step_delay);
        assert(segment.ramp.accel_count == expected.ramp.accel_count);
        assert(segment.ramp.remainder == expected.ramp.remainder);
        for (unsigned int i = 0U; i < AXIS_COUNT - 1U; i++)
            assert(segment.interpolation.error[i] == expected.interpolation.error[i]);

        uint32_t elapsed = segment.duration_ticks;
        for (uint32_t i = 0U; i < segment.total_steps; i++) {
            uint8_t axes;
            assert(segment.step_delays[i] == expected_remaining);
            assert(elapsed >= expected_remaining);
            elapsed -= expected_remaining;
            assert(STEPPER_InterpolationNext(&expected.interpolation, &axes) ==
                   STEPPER_INTERPOLATION_STEP);
            for (unsigned int axis_index = 0U; axis_index < AXIS_COUNT; axis_index++) {
                if (bit_istrue(axes, bit(axis_index)))
                    segment_axis_steps[axis_index]++;
            }
            expected.ramp.step_count++;
            assert(STEPPER_AdvanceRamp(&expected.ramp));
            expected_remaining = (uint32_t)expected.ramp.step_delay;
        }
        if (expected.interpolation.completed == expected.interpolation.master_steps) {
            assert(elapsed == 0U);
            expected_remaining = 0U;
        } else {
            assert(elapsed < expected_remaining);
            expected_remaining -= elapsed;
        }
        assert(remaining_delay == expected_remaining);
        assert(prepared.interpolation.completed == expected.interpolation.completed);
        assert(prepared.ramp.step_delay == expected.ramp.step_delay);
        assert(prepared.ramp.remainder == expected.ramp.remainder);
        for (unsigned int i = 0U; i < AXIS_COUNT - 1U; i++)
            assert(prepared.interpolation.error[i] == expected.interpolation.error[i]);
        segment_ticks += segment.duration_ticks;
        segment_steps += segment.total_steps;
        assert(segment_buffer_enqueue(&buffer, &segment));
        assert(segment_buffer_peek(&buffer, &received));
        assert(received->duration_ticks == segment.duration_ticks);
        verify_segment_replay(received, &buffer, &replay, &replay_ticks, replay_axis_steps);
        assert(segment_buffer_dequeue(&buffer));
    }
    assert(segment_steps == 200U);
    assert(segment_axis_steps[AXIS_X] == 200U);
    assert(segment_axis_steps[AXIS_Y] == 100U);
    assert(segment_axis_steps[AXIS_Z] == 60U);
    assert(segment_axis_steps[AXIS_A] == 0U);
    assert(segment_ticks == expected_ticks);
    assert(replay_ticks == expected_ticks);
    assert(replay_axis_steps[AXIS_X] == 200U);
    assert(replay_axis_steps[AXIS_Y] == 100U);
    assert(replay_axis_steps[AXIS_Z] == 60U);
    assert(remaining_delay == 0U);
    assert(prepared.ramp.state == STOP);

    /* A segment boundary must not leave a wait or remainder shorter than the
     * step interrupt can service (STEPPER_MIN_EVENT_US, 250 ticks here). */
    {
        const struct {
            double rate;
            uint32_t period;
            uint32_t first_steps;
            uint32_t first_duration;
            uint32_t next_delay;
        } cases[] = {
            {1000.2, 6249U, 10U, 62490U, 6249U},
            {900.45, 6941U, 9U, 62469U, 6941U},
            {700.36, 8924U, 7U, 62468U, 8924U}
        };
        for (unsigned int i = 0U; i < sizeof(cases) / sizeof(cases[0]); i++) {
            assert(STEPPER_PrepareMoveWithBoundaryRates(
                axis, (const int32_t[AXIS_COUNT]){50, 0, 0, 0},
                cases[i].rate, cases[i].rate, cases[i].rate,
                10000.0, 6250000U, &prepared));
            assert(prepared.ramp.step_delay == (int32_t)cases[i].period);
            remaining_delay = cases[i].period;
            replay = prepared.interpolation;
            replay_ticks = 0U;
            for (unsigned int j = 0U; j < AXIS_COUNT; j++)
                replay_axis_steps[j] = 0U;
            uint32_t segments = 0U;
            while (remaining_delay != 0U) {
                assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
                if (segments++ == 0U) {
                    assert(segment.total_steps == cases[i].first_steps);
                    assert(segment.duration_ticks == cases[i].first_duration);
                    assert(remaining_delay == cases[i].next_delay);
                }
                assert(segment_buffer_enqueue(&buffer, &segment));
                assert(segment_buffer_peek(&buffer, &received));
                verify_segment_replay(received, &buffer, &replay, &replay_ticks,
                                      replay_axis_steps);
                assert(segment_buffer_dequeue(&buffer));
            }
            assert(replay.completed == 50U && replay_axis_steps[AXIS_X] == 50U);
            assert(replay_ticks == (uint64_t)cases[i].period * 50U);
        }
    }

    /* Reject malformed segments without changing the cursor or event outputs. */
    {
        stepper_segment_cursor_t cursor = {0};
        cursor.elapsed_ticks = 123U;
        uint32_t saved_delay = segment.step_delays[0];
        assert(segment.total_steps > 0U);
        segment.step_delays[0] = 0U;
        assert(!STEPPER_SegmentBegin(&segment, &cursor));
        assert(!segment_buffer_enqueue(&buffer, &segment));
        assert(segment_buffer_count(&buffer, &count) && count == 0U);
        assert(STEPPER_QueueSegmentBegin(&buffer, &queue_cursor) == STEPPER_QUEUE_EMPTY);
        assert(cursor.segment == NULL && cursor.elapsed_ticks == 123U);
        segment.step_delays[0] = saved_delay;
        int64_t saved_error = segment.interpolation.error[0];
        segment.interpolation.error[0] += 1;
        stepper_interpolation_t plausible = segment.interpolation;
        uint8_t plausible_axes;
        assert(STEPPER_InterpolationNext(&plausible, &plausible_axes) ==
               STEPPER_INTERPOLATION_STEP);
        assert(!STEPPER_SegmentBegin(&segment, &cursor));
        assert(!segment_buffer_enqueue(&buffer, &segment));
        assert(segment_buffer_count(&buffer, &count) && count == 0U);
        segment.interpolation.error[0] = saved_error;
        #if !defined(_A_PIN)
        for (unsigned int i = 0U; i < AXIS_COUNT - 1U; i++) {
            if (segment.interpolation.follower_axis[i] == AXIS_A) {
                int64_t saved_error = segment.interpolation.error[i];
                segment.interpolation.error[i] = 0;
                assert(!STEPPER_SegmentBegin(&segment, &cursor));
                segment.interpolation.error[i] = saved_error;
            }
        }
        #endif
        assert(STEPPER_SegmentBegin(&segment, &cursor));
        cursor.step_index = segment.total_steps + 1U;
        uint32_t ticks = 77U;
        uint8_t axes = 55U;
        assert(STEPPER_SegmentNext(&cursor, &ticks, &axes) == STEPPER_SEGMENT_ERROR);
        assert(cursor.step_index == segment.total_steps + 1U);
        assert(ticks == 77U && axes == 55U);
    }

    /* A slow move contains wait-only segments as well as four-axis steps. */
    {
        const int32_t slow_steps[AXIS_COUNT] = {
            2, -1, 1,
            #if defined(_A_PIN)
            1
            #else
            0
            #endif
        };
        assert(STEPPER_PrepareMove(
            axis, slow_steps, 10.0, 100.0, 6250000U, &prepared));
        stepper_ramp_t expected_ramp = prepared.ramp;
        uint64_t slow_expected_ticks = 0U;
        for (uint32_t i = 0U; i < expected_ramp.total_steps; i++) {
            slow_expected_ticks += (uint32_t)expected_ramp.step_delay;
            expected_ramp.step_count++;
            assert(STEPPER_AdvanceRamp(&expected_ramp));
        }
        replay = prepared.interpolation;
        replay_ticks = 0U;
        for (unsigned int i = 0U; i < AXIS_COUNT; i++)
            replay_axis_steps[i] = 0U;
        remaining_delay = (uint32_t)prepared.ramp.step_delay;
        uint32_t wait_segments = 0U;
        uint32_t segments = 0U;
        while (remaining_delay != 0U) {
            assert(++segments < 100U);
            assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
            if (segment.total_steps == 0U)
                wait_segments++;
            assert(segment_buffer_enqueue(&buffer, &segment));
            assert(segment_buffer_peek(&buffer, &received));
            verify_segment_replay(received, &buffer, &replay, &replay_ticks,
                                  replay_axis_steps);
            assert(segment_buffer_dequeue(&buffer));
            if (remaining_delay != 0U)
                assert(STEPPER_QueueSegmentBegin(&buffer, &queue_cursor) ==
                       STEPPER_QUEUE_EMPTY);
        }
        assert(wait_segments > 0U && replay.completed == 2U);
        assert(replay_ticks == slow_expected_ticks);
        assert(replay_axis_steps[AXIS_X] == 2U);
        assert(replay_axis_steps[AXIS_Y] == 1U);
        assert(replay_axis_steps[AXIS_Z] == 1U);
        #if defined(_A_PIN)
        assert(replay_axis_steps[AXIS_A] == 1U);
        #else
        assert(replay_axis_steps[AXIS_A] == 0U);
        #endif
    }

    /* A nonzero-entry deceleration can be prepared and replayed to rest. */
    {
        const double entry_rate = 800.0;
        const double acceleration = 8000.0;
        const uint32_t stop_steps = 40U;
        assert(STEPPER_PrepareMoveWithBoundaryRates(
            axis, (const int32_t[AXIS_COUNT]){40, -20, 10, 0},
            entry_rate, entry_rate, 0.0, acceleration, 6250000U, &prepared));
        assert(segment_buffer_init(&buffer));
        remaining_delay = (uint32_t)prepared.ramp.step_delay;
        uint64_t elapsed = 0U;
        uint64_t previous_step = 0U;
        uint32_t steps = 0U;
        uint32_t axis_counts[AXIS_COUNT] = {0};
        while (remaining_delay != 0U) {
            assert(STEPPER_ServiceSegments(&buffer, &prepared, &remaining_delay));
            stepper_segment_cursor_t cursor;
            assert(STEPPER_QueueSegmentBegin(&buffer, &cursor) == STEPPER_QUEUE_READY);
            for (;;) {
                uint32_t ticks;
                uint8_t axes;
                stepper_segment_result_t result = STEPPER_SegmentNext(&cursor, &ticks, &axes);
                if (result == STEPPER_SEGMENT_COMPLETE)
                    break;
                assert(result == STEPPER_SEGMENT_STEP || result == STEPPER_SEGMENT_WAIT);
                elapsed += ticks;
                if (result == STEPPER_SEGMENT_WAIT) {
                    assert(axes == 0U);
                    continue;
                }
                assert(steps < stop_steps);
                double start = sqrt(entry_rate * entry_rate -
                                    2.0 * acceleration * steps);
                double end = sqrt(entry_rate * entry_rate -
                                  2.0 * acceleration * (steps + 1U));
                double ideal = 2.0 * 6250000.0 / (start + end);
                assert(fabs((double)(elapsed - previous_step) - ideal) <=
                       fmax(1.0, ideal * 0.01));
                previous_step = elapsed;
                for (unsigned int i = 0U; i < AXIS_COUNT; i++) {
                    if (bit_istrue(axes, bit(i)))
                        axis_counts[i]++;
                }
                steps++;
            }
            assert(segment_buffer_dequeue(&buffer));
        }
        assert(steps == stop_steps && prepared.ramp.state == STOP);
        assert(axis_counts[AXIS_X] == 40U && axis_counts[AXIS_Y] == 20U);
        assert(axis_counts[AXIS_Z] == 10U && axis_counts[AXIS_A] == 0U);
        assert(previous_step == elapsed);
    }

    /* A scheduled event is not part of the confirmed execution position. */
    {
        int32_t execution_steps[AXIS_COUNT] = {100, -50, 25, 0};
        #if defined(_A_PIN)
        execution_steps[AXIS_A] = -20;
        #endif
        assert(STEPPER_PrepareMoveWithBoundaryRates(
            axis, execution_steps, 1200.0, 1200.0, 1200.0, 8000.0,
            6250000U, &prepared));
        stepper_interpolation_t executed = prepared.interpolation;
        remaining_delay = (uint32_t)prepared.ramp.step_delay;
        assert(segment_buffer_init(&buffer));
        stepper_segment_execution_t execution = {0};
        execution.pending = STEPPER_SEGMENT_ERROR;
        assert(STEPPER_ExecutionBegin(&buffer, &execution) == STEPPER_QUEUE_EMPTY);
        assert(execution.pending == STEPPER_SEGMENT_ERROR);
        assert(STEPPER_ExecutionBegin(&buffer, NULL) == STEPPER_QUEUE_ERROR);
        assert(STEPPER_ServiceSegments(&buffer, &prepared, &remaining_delay));
        assert(STEPPER_ExecutionBegin(&buffer, &execution) == STEPPER_QUEUE_READY);
        assert(prepared.interpolation.completed > execution.confirmed.interpolation.completed);

        uint32_t steps = 0U;
        bool saw_wait = false;
        for (;;) {
            uint32_t ticks = 123U;
            uint8_t axes = 123U;
            uint32_t confirmed_elapsed = execution.confirmed.elapsed_ticks;
            stepper_segment_result_t result =
                STEPPER_ExecutionSchedule(&execution, &ticks, &axes);
            if (result == STEPPER_SEGMENT_COMPLETE) {
                assert(ticks == 123U && axes == 123U);
                break;
            }
            assert(result == STEPPER_SEGMENT_STEP || result == STEPPER_SEGMENT_WAIT);
            assert(ticks > 0U);
            assert(execution.confirmed.interpolation.completed == executed.completed);
            assert(execution.confirmed.elapsed_ticks == confirmed_elapsed);
            uint32_t blocked_ticks = 456U;
            uint8_t blocked_axes = 78U;
            assert(STEPPER_ExecutionSchedule(&execution, &blocked_ticks, &blocked_axes) ==
                   STEPPER_SEGMENT_ERROR);
            assert(blocked_ticks == 456U && blocked_axes == 78U);
            assert(!STEPPER_ExecutionConfirm(&execution,
                result == STEPPER_SEGMENT_STEP ? STEPPER_SEGMENT_WAIT : STEPPER_SEGMENT_STEP));
            assert(execution.confirmed.interpolation.completed == executed.completed);

            if (result == STEPPER_SEGMENT_STEP) {
                uint8_t expected_axes;
                assert(STEPPER_InterpolationNext(&executed, &expected_axes) ==
                       STEPPER_INTERPOLATION_STEP);
                assert(axes == expected_axes);
                assert(execution.scheduled.interpolation.completed == executed.completed);
                steps++;
            } else {
                assert(axes == 0U);
                assert(execution.scheduled.interpolation.completed == executed.completed);
                saw_wait = true;
            }
            assert(STEPPER_ExecutionConfirm(&execution, result));
            assert(execution.confirmed.interpolation.completed == executed.completed);
            assert(execution.confirmed.elapsed_ticks == confirmed_elapsed + ticks);
            assert(!STEPPER_ExecutionConfirm(&execution, result));
        }
        assert(steps > 0U && saw_wait);
        assert(segment_buffer_dequeue(&buffer));

        /* A wait-only segment must not advance before its timer expires. */
        assert(STEPPER_PrepareMove(
            axis, (const int32_t[AXIS_COUNT]){10, 0, 0, 0},
            1000.0, 100.0, 6250000U, &prepared));
        remaining_delay = (uint32_t)prepared.ramp.step_delay;
        assert(STEPPER_ServiceSegments(&buffer, &prepared, &remaining_delay));
        assert(STEPPER_ExecutionBegin(&buffer, &execution) == STEPPER_QUEUE_READY);
        uint32_t ticks = 0U;
        uint8_t axes = 1U;
        assert(STEPPER_ExecutionSchedule(&execution, &ticks, &axes) ==
               STEPPER_SEGMENT_WAIT);
        assert(ticks > 0U && axes == 0U);
        assert(execution.confirmed.elapsed_ticks == 0U);
        assert(execution.confirmed.interpolation.completed == 0U);
        assert(STEPPER_ExecutionConfirm(&execution, STEPPER_SEGMENT_WAIT));
        assert(execution.confirmed.elapsed_ticks == ticks);
        assert(execution.confirmed.interpolation.completed == 0U);
        assert(STEPPER_ExecutionSchedule(&execution, &ticks, &axes) ==
               STEPPER_SEGMENT_COMPLETE);
        assert(segment_buffer_dequeue(&buffer));
    }

    /* A prepared hold stops early without resetting the interpolation path. */
    {
        int32_t hold_axis_steps[AXIS_COUNT] = {100, -50, 25, 0};
        #if defined(_A_PIN)
        hold_axis_steps[AXIS_A] = -20;
        #endif
        assert(STEPPER_PrepareMoveWithBoundaryRates(
            axis, hold_axis_steps, 800.0, 800.0, 800.0, 8000.0,
            6250000U, &prepared));
        uint8_t axes;
        for (uint32_t i = 0U; i < 13U; i++) {
            assert(STEPPER_InterpolationNext(&prepared.interpolation, &axes) ==
                   STEPPER_INTERPOLATION_STEP);
            prepared.ramp.step_count++;
            assert(STEPPER_AdvanceRamp(&prepared.ramp));
        }
        stepper_move_t before_hold = prepared;
        stepper_interpolation_t expected_path = prepared.interpolation;

        assert(!STEPPER_PrepareHold(NULL, 800.0));
        assert(!STEPPER_PrepareHold(&prepared, 0.0));
        assert(!STEPPER_PrepareHold(&prepared, NAN));
        assert(!STEPPER_PrepareHold(&prepared, 1001.0));
        prepared.ramp.state = STOP;
        assert(!STEPPER_PrepareHold(&prepared, 800.0));
        prepared.ramp.state = before_hold.ramp.state;
        prepared.ramp.step_count = prepared.ramp.total_steps;
        assert(!STEPPER_PrepareHold(&prepared, 800.0));
        prepared.ramp.step_count = before_hold.ramp.step_count;
        prepared.acceleration = 2000.0;
        assert(!STEPPER_PrepareHold(&prepared, 800.0));
        assert(prepared.interpolation.completed == before_hold.interpolation.completed);
        assert(prepared.ramp.step_count == before_hold.ramp.step_count);
        assert(prepared.ramp.step_delay == before_hold.ramp.step_delay);
        assert(bit_isfalse(prepared.flags, STEPPER_HOLD_ACTIVE));
        prepared.acceleration = before_hold.acceleration;

        assert(STEPPER_PrepareHold(&prepared, 800.0));
        assert(prepared.ramp.total_steps == 40U);
        assert(prepared.ramp.state == DECEL);
        assert(bit_istrue(prepared.flags, STEPPER_HOLD_ACTIVE));
        assert(!STEPPER_PrepareHold(&prepared, 800.0));
        assert(segment_buffer_init(&buffer));
        remaining_delay = (uint32_t)prepared.ramp.step_delay;
        uint32_t hold_steps = 0U;
        uint64_t elapsed = 0U;
        uint64_t previous_step = 0U;
        while (remaining_delay != 0U) {
            assert(STEPPER_ServiceSegments(&buffer, &prepared, &remaining_delay));
            stepper_segment_cursor_t cursor;
            assert(STEPPER_QueueSegmentBegin(&buffer, &cursor) == STEPPER_QUEUE_READY);
            for (;;) {
                uint32_t ticks;
                stepper_segment_result_t result = STEPPER_SegmentNext(&cursor, &ticks, &axes);
                if (result == STEPPER_SEGMENT_COMPLETE)
                    break;
                assert(result == STEPPER_SEGMENT_STEP || result == STEPPER_SEGMENT_WAIT);
                elapsed += ticks;
                if (result == STEPPER_SEGMENT_WAIT) {
                    assert(axes == 0U);
                    continue;
                }
                uint8_t expected_axes;
                assert(STEPPER_InterpolationNext(&expected_path, &expected_axes) ==
                       STEPPER_INTERPOLATION_STEP);
                assert(axes == expected_axes);
                double start = sqrt(800.0 * 800.0 - 2.0 * 8000.0 * hold_steps);
                double end = sqrt(800.0 * 800.0 - 2.0 * 8000.0 * (hold_steps + 1U));
                double ideal = 2.0 * 6250000.0 / (start + end);
                assert(fabs((double)(elapsed - previous_step) - ideal) <=
                       fmax(1.0, ideal * 0.01));
                previous_step = elapsed;
                hold_steps++;
            }
            assert(segment_buffer_dequeue(&buffer));
        }
        assert(hold_steps == 40U && previous_step == elapsed);
        assert(prepared.ramp.state == STOP);
        assert(prepared.interpolation.completed == 53U);
        assert(prepared.interpolation.completed == expected_path.completed);
        for (unsigned int i = 0U; i < AXIS_COUNT - 1U; i++)
            assert(prepared.interpolation.error[i] == expected_path.error[i]);

        CNC_State previous_state = cnc_runtime.state;
        cnc_runtime.state = STATE_HOLD;
        assert(STEPPER_PrepareResume(&prepared));
        assert(prepared.ramp.total_steps == 47U);
        assert(prepared.interpolation.completed == 53U);
        assert(bit_istrue(prepared.flags, STEPPER_HOLD_ACTIVE));
        cnc_runtime.state = previous_state;
    }

    /* A stop can continue into a block with a different step scale. */
    {
        stepper_move_t blocks[2];
        int32_t first_steps[AXIS_COUNT] = {32, -16, 8, 0};
        int32_t second_steps[AXIS_COUNT] = {72, -36, 18, 0};
        #if defined(_A_PIN)
        first_steps[AXIS_A] = -4;
        second_steps[AXIS_A] = -9;
        #endif
        assert(STEPPER_PrepareMoveWithBoundaryRates(
            axis, first_steps, 1000.0, 1000.0, 1000.0, 10000.0,
            6250000U, &blocks[0]));
        assert(STEPPER_PrepareMoveWithBoundaryRates(
            axis, second_steps, 1200.0, 1200.0, 1200.0, 20000.0,
            6250000U, &blocks[1]));
        {
            stepper_move_t path[2] = {blocks[0], blocks[1]};
            double scales[2] = {20.0, 40.0};
            double limits[2] = {0.0, 29.0};
            size_t used = 99U;
            assert(!STEPPER_PrepareHoldPath(path, scales, limits, 2U,
                                            1000.0, &used));
            assert(used == 99U);
            assert(bit_isfalse(path[0].flags | path[1].flags, STEPPER_HOLD_ACTIVE));
            assert(path[0].ramp.total_steps == 32U);
            assert(path[1].ramp.total_steps == 72U);

            limits[1] = 30.0;
            assert(!STEPPER_PrepareHoldPath(path, scales, limits, 1U,
                                            1000.0, &used));
            assert(used == 99U);
            scales[1] = 0.0;
            assert(!STEPPER_PrepareHoldPath(path, scales, limits, 2U,
                                            1000.0, &used));
            assert(used == 99U);
            scales[1] = 40.0;
            assert(STEPPER_PrepareHoldPath(path, scales, limits, 2U,
                                           1000.0, &used));
            assert(used == 2U);
            assert(path[0].ramp.total_steps == 32U);
            assert(path[1].ramp.total_steps == 36U);
            assert(bit_istrue(path[0].flags, STEPPER_HOLD_ACTIVE));
            assert(bit_istrue(path[1].flags, STEPPER_HOLD_ACTIVE));
            const double rates[2] = {1000.0, 1200.0};
            const double accelerations[2] = {10000.0, 20000.0};
            for (unsigned int block = 0U; block < 2U; block++) {
                for (uint32_t step = 0U; step < path[block].ramp.total_steps; step++) {
                    double squared = rates[block] * rates[block];
                    double start = sqrt(fmax(0.0, squared -
                                             2.0 * accelerations[block] * step));
                    double end = sqrt(fmax(0.0, squared -
                                           2.0 * accelerations[block] * (step + 1U)));
                    double ideal = 2.0 * 6250000.0 / (start + end);
                    assert(fabs(path[block].ramp.step_delay - ideal) <=
                           fmax(1.0, ideal * 0.01));
                    path[block].ramp.step_count++;
                    assert(STEPPER_AdvanceRamp(&path[block].ramp));
                }
                assert(path[block].ramp.state == STOP);
            }
        }
        double exit_rate = 123.0;
        assert(!STEPPER_PrepareHoldThroughBlock(NULL, 1000.0, &exit_rate));
        assert(!STEPPER_PrepareHoldThroughBlock(&blocks[0], NAN, &exit_rate));
        assert(!STEPPER_PrepareHoldThroughBlock(&blocks[0], 1000.0, NULL));
        assert(exit_rate == 123.0);
        assert(!STEPPER_PrepareHold(&blocks[0], 1000.0));
        assert(blocks[0].ramp.total_steps == 32U);
        assert(bit_isfalse(blocks[0].flags, STEPPER_HOLD_ACTIVE));
        assert(STEPPER_PrepareHoldThroughBlock(&blocks[0], 1000.0, &exit_rate));
        assert(fabs(exit_rate - 600.0) < 0.000001);
        double next_entry = exit_rate / 20.0 * 40.0;
        assert(STEPPER_PrepareHoldThroughBlock(&blocks[1], next_entry, &exit_rate));
        assert(exit_rate == 0.0);
        assert(blocks[0].ramp.total_steps == 32U);
        assert(blocks[1].ramp.total_steps == 36U);

        const double entry_rates[2] = {1000.0, next_entry};
        const double accelerations[2] = {10000.0, 20000.0};
        const uint32_t expected_counts[2] = {32U, 36U};
        for (unsigned int block = 0U; block < 2U; block++) {
            stepper_interpolation_t expected = blocks[block].interpolation;
            uint32_t count = 0U;
            uint64_t elapsed = 0U;
            uint64_t previous_step = 0U;
            remaining_delay = (uint32_t)blocks[block].ramp.step_delay;
            assert(segment_buffer_init(&buffer));
            while (remaining_delay != 0U) {
                assert(STEPPER_ServiceSegments(&buffer, &blocks[block], &remaining_delay));
                stepper_segment_cursor_t cursor;
                assert(STEPPER_QueueSegmentBegin(&buffer, &cursor) == STEPPER_QUEUE_READY);
                for (;;) {
                    uint32_t ticks;
                    uint8_t axes;
                    stepper_segment_result_t result =
                        STEPPER_SegmentNext(&cursor, &ticks, &axes);
                    if (result == STEPPER_SEGMENT_COMPLETE)
                        break;
                    assert(result == STEPPER_SEGMENT_STEP || result == STEPPER_SEGMENT_WAIT);
                    elapsed += ticks;
                    if (result == STEPPER_SEGMENT_WAIT) {
                        assert(axes == 0U);
                        continue;
                    }
                    uint8_t expected_axes;
                    assert(STEPPER_InterpolationNext(&expected, &expected_axes) ==
                           STEPPER_INTERPOLATION_STEP);
                    assert(axes == expected_axes);
                    double squared = entry_rates[block] * entry_rates[block];
                    double start = sqrt(fmax(0.0, squared -
                        2.0 * accelerations[block] * count));
                    double end = sqrt(fmax(0.0, squared -
                        2.0 * accelerations[block] * (count + 1U)));
                    double ideal = 2.0 * 6250000.0 / (start + end);
                    assert(fabs((double)(elapsed - previous_step) - ideal) <=
                           fmax(1.0, ideal * 0.01));
                    previous_step = elapsed;
                    count++;
                }
                assert(segment_buffer_dequeue(&buffer));
            }
            assert(count == expected_counts[block]);
            assert(previous_step == elapsed);
            assert(blocks[block].interpolation.completed == expected.completed);
            assert(blocks[block].ramp.state == STOP);
        }
        assert(blocks[0].interpolation.completed == blocks[0].interpolation.master_steps);
        assert(blocks[1].interpolation.completed < blocks[1].interpolation.master_steps);

        assert(STEPPER_PrepareMoveWithBoundaryRates(
            axis, (const int32_t[AXIS_COUNT]){50, 0, 0, 0},
            1000.0, 1000.0, 1000.0, 10000.0, 6250000U, &prepared));
        exit_rate = 123.0;
        assert(STEPPER_PrepareHoldThroughBlock(&prepared, 1000.0, &exit_rate));
        assert(exit_rate == 0.0 && prepared.ramp.total_steps == 50U);
    }

    /* A prematurely stopped ramp must not silently truncate the path. */
    {
        assert(STEPPER_PrepareMove(
            axis, (const int32_t[AXIS_COUNT]){100, 0, 0, 0},
            1000.0, 8000.0, 6250000U, &prepared));
        prepared.ramp.state = DECEL;
        prepared.ramp.accel_count = -1;
        remaining_delay = 32U;
        uint32_t saved_hold_delay = remaining_delay;
        segment.duration_ticks = 123U;
        assert(!STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
        bit_true(prepared.flags, STEPPER_HOLD_ACTIVE);
        assert(!STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
        assert(prepared.interpolation.completed == 0U);
        assert(prepared.ramp.step_count == 0U);
        assert(remaining_delay == saved_hold_delay);
        assert(segment.duration_ticks == 123U);
    }

    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){25, 0, 0, 0},
        1000.0, 10000.0, 6250000U, &prepared));
    assert(KINEMATICS_PrepareRampWithBoundaryRates(
        25U, 1000.0, 1000.0, 1000.0, 10000.0, 6250000U, &prepared.ramp));
    remaining_delay = (uint32_t)prepared.ramp.step_delay;
    for (uint32_t i = 0U; i < 3U; i++) {
        assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
        assert(segment.total_steps == (i == 2U ? 5U : 10U));
        assert(segment.duration_ticks == (i == 2U ? 31250U : 62500U));
        assert(segment.ramp.step_delay == 6250);
    }
    assert(remaining_delay == 0U);
    assert(prepared.ramp.state == STOP);
    assert(prepared.interpolation.completed == 25U);

    /* A nonzero-entry ramp keeps its timing across segment boundaries. */
    {
        const double entry_rate = 100.0;
        const double acceleration = 10000.0;
        const double exit_rate = sqrt(entry_rate * entry_rate +
                                      2.0 * acceleration * 100.0);
        assert(STEPPER_PrepareMoveWithBoundaryRates(
            axis, (const int32_t[AXIS_COUNT]){100, -50, 25, 0},
            exit_rate, entry_rate, exit_rate, acceleration, 6250000U, &prepared));
        remaining_delay = (uint32_t)prepared.ramp.step_delay;
        uint64_t elapsed_ticks = 0U;
        uint64_t last_step_tick = 0U;
        uint32_t steps = 0U;

        while (remaining_delay != 0U) {
            assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
            uint64_t event_tick = elapsed_ticks;
            for (uint32_t i = 0U; i < segment.total_steps; i++) {
                event_tick += segment.step_delays[i];
                assert(event_tick <= elapsed_ticks + segment.duration_ticks);
                double start_rate = sqrt(entry_rate * entry_rate +
                                         2.0 * acceleration * steps);
                double end_rate = sqrt(entry_rate * entry_rate +
                                       2.0 * acceleration * (steps + 1U));
                double interval = 2.0 * 6250000.0 / (start_rate + end_rate);
                assert(fabs((double)(event_tick - last_step_tick) - interval) <=
                       fmax(1.0, interval * 0.01));
                last_step_tick = event_tick;
                steps++;
            }
            elapsed_ticks += segment.duration_ticks;
        }
        assert(steps == 100U && prepared.ramp.state == STOP);
        assert(last_step_tick == elapsed_ticks);
        assert(!STEPPER_PrepareMoveWithBoundaryRates(
            axis, (const int32_t[AXIS_COUNT]){100, -50, 25, 0},
            2000.0, entry_rate, 2000.0, acceleration, 6250000U, &prepared));
        assert(prepared.interpolation.completed == 100U);
        assert(prepared.ramp.state == STOP);
    }

    /* A segment also ends when its per-step delay array is full. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){1500, 0, 0, 0},
        125000.0, 1000000000.0, 6250000U, &prepared));
    assert(KINEMATICS_PrepareRampWithBoundaryRates(
        1500U, 125000.0, 125000.0, 125000.0, 1000000000.0,
        6250000U, &prepared.ramp));
    remaining_delay = (uint32_t)prepared.ramp.step_delay;
    assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.total_steps == SEGMENT_STEP_CAPACITY);
    assert(segment.duration_ticks == SEGMENT_STEP_CAPACITY * 50U);
    assert(segment.step_delays[0] == 50U);
    assert(segment.step_delays[SEGMENT_STEP_CAPACITY - 1U] == 50U);
    assert(remaining_delay == 50U);
    assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.total_steps == 1500U - SEGMENT_STEP_CAPACITY);
    assert(segment.duration_ticks == (1500U - SEGMENT_STEP_CAPACITY) * 50U);
    assert(remaining_delay == 0U && prepared.ramp.state == STOP);

    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){1, 0, 0, 0},
        1000.0, 1000000000.0, 6250000U, &prepared));
    remaining_delay = (uint32_t)prepared.ramp.step_delay;
    assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.total_steps == 1U && segment.duration_ticks == 6250U);
    assert(remaining_delay == 0U && prepared.ramp.state == STOP);
    {
        stepper_segment_cursor_t cursor = {0};
        segment.duration_ticks++;
        assert(!STEPPER_SegmentBegin(&segment, &cursor));
        segment.duration_ticks--;
        assert(STEPPER_SegmentBegin(&segment, &cursor));
    }
    assert(!STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.duration_ticks == 6250U);

    #if defined(_A_PIN)
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){23, -9, 4, -3},
        1000.0, 10000.0, 6250000U, &prepared));
    expected = prepared;
    for (unsigned int i = 0U; i < AXIS_COUNT; i++)
        segment_axis_steps[i] = 0U;
    remaining_delay = (uint32_t)prepared.ramp.step_delay;
    segment_steps = 0U;
    while (prepared.interpolation.completed < prepared.interpolation.master_steps) {
        assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
        assert(segment.direction[AXIS_A] == -1);
        for (uint32_t i = 0U; i < segment.total_steps; i++) {
            uint8_t axes;
            assert(STEPPER_InterpolationNext(&expected.interpolation, &axes) ==
                   STEPPER_INTERPOLATION_STEP);
            for (unsigned int axis_index = 0U; axis_index < AXIS_COUNT; axis_index++) {
                if (bit_istrue(axes, bit(axis_index)))
                    segment_axis_steps[axis_index]++;
            }
        }
        segment_steps += segment.total_steps;
    }
    assert(segment_steps == 23U);
    assert(segment_axis_steps[AXIS_X] == 23U);
    assert(segment_axis_steps[AXIS_Y] == 9U);
    assert(segment_axis_steps[AXIS_Z] == 4U);
    assert(segment_axis_steps[AXIS_A] == 3U);
    #endif

    /* Slow initial steps can span multiple wait-only segments. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){10, 0, 0, 0},
        1000.0, 100.0, 6250000U, &prepared));
    remaining_delay = (uint32_t)prepared.ramp.step_delay;
    assert(remaining_delay > 62500U);
    uint32_t segment_initial_delay = remaining_delay;
    uint32_t saved_delay;
    assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.total_steps == 0U && segment.duration_ticks == 62500U);
    assert(segment.remaining_delay == segment_initial_delay);
    assert(remaining_delay == segment_initial_delay - 62500U);
    assert(prepared.interpolation.completed == 0U);

    while (remaining_delay > 62500U) {
        saved_delay = remaining_delay;
        assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
        assert(segment.total_steps == 0U && segment.duration_ticks == 62500U);
        assert(remaining_delay == saved_delay - 62500U);
    }
    assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.total_steps == 1U);
    assert(prepared.interpolation.completed == 1U);

    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){10, 0, 0, 0},
        1000.0, 100.0, 6250000U, &prepared));
    remaining_delay = 62501U;
    assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.duration_ticks == 62251U && segment.total_steps == 0U);
    assert(remaining_delay == 250U);

    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, 0, 0, 0},
        1000.2, 1000000000.0, 6250000U, &prepared));
    assert(prepared.ramp.step_delay == 6249);
    remaining_delay = 32U;
    assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.duration_ticks == 62272U && segment.total_steps == 10U);
    assert(remaining_delay == 250U);

    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){10, 0, 0, 0},
        1000.0, 100.0, 6250000U, &prepared));
    remaining_delay = 62500U;
    assert(STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.duration_ticks == 62500U && segment.total_steps == 1U);
    assert(prepared.interpolation.completed == 1U);

    /* Urgent events or invalid delays leave all producer outputs unchanged. */
    saved_delay = remaining_delay;
    uint32_t saved_completed = prepared.interpolation.completed;
    segment.duration_ticks = 123U;
    const uint8_t events[] = {EXEC_RESET, EXEC_ALARM, EXEC_FEED_HOLD};
    for (unsigned int i = 0U; i < sizeof(events) / sizeof(events[0]); i++) {
        CNC_ExecuteSet(events[i]);
        assert(!STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
        assert(remaining_delay == saved_delay);
        assert(prepared.interpolation.completed == saved_completed);
        assert(segment.duration_ticks == 123U);
        (void)CNC_ExecuteTake(events[i]);
    }
    remaining_delay = 0U;
    assert(!STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.duration_ticks == 123U);
    assert(!STEPPER_PrepareSegment(NULL, &remaining_delay, &segment));
    assert(!STEPPER_PrepareSegment(&prepared, NULL, &segment));
    assert(!STEPPER_PrepareSegment(&prepared, &remaining_delay, NULL));

    remaining_delay = 31U;
    assert(!STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(remaining_delay == 31U);
    assert(prepared.interpolation.completed == saved_completed);
    assert(segment.duration_ticks == 123U);

    prepared.ramp.state = ACCEL;
    prepared.ramp.accel_count = INT32_MAX - 1;
    prepared.ramp.step_delay = prepared.ramp.min_delay;
    prepared.ramp.max_step_limit = UINT32_MAX;
    prepared.ramp.decel_start = UINT32_MAX;
    remaining_delay = 32U;
    assert(!STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(remaining_delay == 32U);
    assert(prepared.interpolation.completed == saved_completed);
    assert(prepared.ramp.accel_count == INT32_MAX - 1);
    assert(segment.duration_ticks == 123U);
    prepared.ramp.accel_count = 0;
    prepared.timer_frequency = 12500000U;
    assert(!STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.duration_ticks == 123U);
    prepared.timer_frequency = 6250000U;
    prepared.ramp.min_delay = 1;
    assert(!STEPPER_PrepareSegment(&prepared, &remaining_delay, &segment));
    assert(segment.duration_ticks == 123U);

    /* A full or interrupted segment queue must not advance the producer. */
    assert(segment_buffer_init(&buffer));
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, -100, 60, 0},
        1000.0, 10000.0, 6250000U, &prepared));
    remaining_delay = (uint32_t)prepared.ramp.step_delay;
    for (unsigned int i = 0U; i < SEGMENT_BUFFER_SIZE - 1U; i++)
        assert(STEPPER_ServiceSegments(&buffer, &prepared, &remaining_delay));
    assert(segment_buffer_count(&buffer, &count) && count == 5U);
    saved_delay = remaining_delay;
    saved_completed = prepared.interpolation.completed;
    assert(!STEPPER_ServiceSegments(&buffer, &prepared, &remaining_delay));
    assert(remaining_delay == saved_delay);
    assert(prepared.interpolation.completed == saved_completed);
    assert(segment_buffer_count(&buffer, &count) && count == 5U);
    assert(segment_buffer_dequeue(&buffer));

    const step_segment_t* front;
    assert(segment_buffer_peek(&buffer, &front));
    uint32_t front_step_count = front->ramp.step_count;
    stepper_move_t invalid = prepared;
    invalid.ramp.min_delay = 0;
    assert(!STEPPER_ServiceSegments(&buffer, &invalid, &remaining_delay));
    assert(invalid.interpolation.completed == saved_completed);
    assert(remaining_delay == saved_delay);
    assert(segment_buffer_count(&buffer, &count) && count == 4U);
    assert(segment_buffer_peek(&buffer, &received));
    assert(received == front && received->ramp.step_count == front_step_count);

    CNC_ExecuteSet(EXEC_FEED_HOLD);
    assert(!STEPPER_ServiceSegments(&buffer, &prepared, &remaining_delay));
    assert(remaining_delay == saved_delay);
    assert(prepared.interpolation.completed == saved_completed);
    assert(segment_buffer_count(&buffer, &count) && count == 4U);
    (void)CNC_ExecuteTake(EXEC_FEED_HOLD);
    assert(STEPPER_ServiceSegments(&buffer, &prepared, &remaining_delay));
    assert(segment_buffer_count(&buffer, &count) && count == 5U);
    assert(!STEPPER_ServiceSegments(NULL, &prepared, &remaining_delay));
    assert(!STEPPER_ServiceSegments(&buffer, NULL, &remaining_delay));
    assert(!STEPPER_ServiceSegments(&buffer, &prepared, NULL));

    /* Prepare a mixed-direction move and register the two timer callbacks. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    assert(stepper_move.direction[AXIS_X] == 1);
    assert(stepper_move.direction[AXIS_Y] == -1);
    assert(stepper_move.direction[AXIS_Z] == 1);

    STEPPER_Initialize();
    assert(tmr23_callback != NULL);
    assert(tmr4_callback != NULL);

    /*
     * Simulate ten step intervals and pulse endings. The last pulse must
     * remain active until Timer4 clears it, even after Timer2/3 stops.
     */
    for (uint16_t i = 0U; i < 10U; i++) {
        if (i == 9U)
            LATDCLR = LATFCLR = 0U;

        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;

        tmr23_callback(0U, tmr23_context);
        assert(tmr4_start_count == (uint32_t)i + 1U);

        if (i == 9U) {
            assert(tmr23_stop_count == 1U);
            assert(tmr4_stop_count == 9U);
            assert(LATDCLR == 0U && LATFCLR == 0U);
        } else {
            assert(tmr23_stop_count == 0U);
        }

        tmr4_callback(0U, tmr4_context);
        assert(tmr4_stop_count == (uint32_t)i + 1U);

        if (i == 9U)
            assert(LATDCLR != 0U && LATFCLR != 0U);
    }

    assert(tmr23_stop_count == 1U);

    assert(cnc_runtime.position_steps[AXIS_X] == 10);
    assert(cnc_runtime.position_steps[AXIS_Y] == -5);
    assert(cnc_runtime.position_steps[AXIS_Z] == 3);
    assert(cnc_runtime.position_steps[AXIS_A] == 0);
    assert(cnc_runtime.execute == 0U);

    /* Invalid move inputs must be rejected without replacing the last move. */
    assert(!STEPPER_PrepareMove(NULL, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    assert(!STEPPER_PrepareMove(axis, axis_steps, 0.0, 10000.0,
                                6250000U, &stepper_move));

    assert(!STEPPER_PrepareMove(
        (const E_AXIS[AXIS_COUNT]){AXIS_X, AXIS_X, AXIS_Z, AXIS_A},
        axis_steps, 1000.0, 10000.0, 6250000U, &stepper_move));

    assert(stepper_move.interpolation.completed == 10U);
    assert(stepper_move.direction[AXIS_Y] == -1);

    /* A ten-step ramp must reach STOP only after its final step. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    for (uint16_t i = 1U; i <= 10U; i++) {
        stepper_move.ramp.step_count = i;
        assert(STEPPER_AdvanceRamp(&stepper_move.ramp));

        if (i < 10U)
            assert(stepper_move.ramp.state != STOP);
    }

    assert(stepper_move.ramp.state == STOP);

    /* A constant-rate block has no deceleration phase. */
    stepper_ramp_t ramp;
    assert(KINEMATICS_PrepareRampWithBoundaryRates(
        3U, 1000.0, 1000.0, 1000.0, 10000.0, 6250000U, &ramp));
    for (uint32_t i = 1U; i <= 3U; i++) {
        ramp.step_count = i;
        assert(STEPPER_AdvanceRamp(&ramp));
        assert(ramp.step_delay == 6250);
        assert(ramp.state == (i == 3U ? STOP : RUN));
    }

    ramp.state = RUN;
    ramp.step_count = 4U;
    assert(!STEPPER_AdvanceRamp(&ramp));
    assert(ramp.state == RUN);

    /* A boundary ramp can finish without interpreting completion as deceleration. */
    ramp = (stepper_ramp_t){0};
    ramp.mode = STEPPER_RAMP_BOUNDARY_ACCEL;
    ramp.state = ACCEL;
    ramp.min_delay = 100;
    ramp.step_delay = 200;
    ramp.total_steps = 3U;
    ramp.step_count = 3U;
    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.state == STOP && ramp.step_delay == 200);

    ramp.state = ACCEL;
    ramp.step_count = 4U;
    assert(!STEPPER_AdvanceRamp(&ramp));
    assert(ramp.state == ACCEL && ramp.step_count == 4U);

    ramp = (stepper_ramp_t){0};
    ramp.mode = STEPPER_RAMP_BOUNDARY_ACCEL;
    ramp.state = ACCEL;
    ramp.min_delay = 100;
    ramp.step_delay = 200;
    ramp.total_steps = 5U;
    ramp.cruise_start = ramp.total_steps;
    ramp.step_count = 1U;
    ramp.virtual_index_q8 = 42U * STEPPER_RAMP_Q8_SCALE +
                            STEPPER_RAMP_Q8_SCALE / 2U;
    ramp.startup_intervals_q8[1] = 180U * STEPPER_RAMP_Q8_SCALE +
                                   STEPPER_RAMP_Q8_SCALE / 2U;
    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.step_delay == 181);
    assert(ramp.interval_q8 == ramp.startup_intervals_q8[1]);
    assert(ramp.virtual_index_q8 == 43U * STEPPER_RAMP_Q8_SCALE +
                                    STEPPER_RAMP_Q8_SCALE / 2U);

    ramp.step_count = 2U;
    ramp.startup_intervals_q8[2] = 99U * STEPPER_RAMP_Q8_SCALE;
    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.step_delay == ramp.min_delay);

    ramp.step_count = 1U;
    ramp.virtual_index_q8 = (uint64_t)INT32_MAX * STEPPER_RAMP_Q8_SCALE;
    assert(!STEPPER_AdvanceRamp(&ramp));
    assert(ramp.virtual_index_q8 == (uint64_t)INT32_MAX * STEPPER_RAMP_Q8_SCALE);

    /* Fractional AVR446 updates must remain close to the ideal trajectory. */
    {
        const double entry_rate = 100.0;
        const double acceleration = 10000.0;
        double start_rate = sqrt(entry_rate * entry_rate + 2.0 * acceleration * 3.0);
        double end_rate = sqrt(entry_rate * entry_rate + 2.0 * acceleration * 4.0);
        double interval = 2.0 * 6250000.0 / (start_rate + end_rate);
        ramp = (stepper_ramp_t){0};
        ramp.mode = STEPPER_RAMP_BOUNDARY_ACCEL;
        ramp.state = ACCEL;
        ramp.total_steps = 20U;
        ramp.cruise_start = ramp.total_steps;
        ramp.min_delay = 1;
        ramp.step_delay = (int32_t)ceil(interval);
        ramp.virtual_index_q8 = 3U * STEPPER_RAMP_Q8_SCALE +
                                STEPPER_RAMP_Q8_SCALE / 2U;
        ramp.interval_q8 = (uint64_t)floor(interval * STEPPER_RAMP_Q8_SCALE + 0.5);

        for (uint32_t i = 4U; i < ramp.total_steps; i++) {
            ramp.step_count = i;
            assert(STEPPER_AdvanceRamp(&ramp));
            start_rate = sqrt(entry_rate * entry_rate + 2.0 * acceleration * i);
            end_rate = sqrt(entry_rate * entry_rate + 2.0 * acceleration * (i + 1U));
            interval = 2.0 * 6250000.0 / (start_rate + end_rate);
            assert(fabs((double)ramp.step_delay - interval) <= fmax(1.0, interval * 0.01));
        }
        ramp.step_count = ramp.total_steps;
        assert(STEPPER_AdvanceRamp(&ramp));
        assert(ramp.state == STOP);

        ramp.state = ACCEL;
        ramp.step_count = 4U;
        ramp.interval_q8 = UINT64_MAX;
        assert(!STEPPER_AdvanceRamp(&ramp));
        assert(ramp.interval_q8 == UINT64_MAX);
    }

    /* A one-step move must also finish its ramp. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){1, 0, 0, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));

    stepper_move.ramp.step_count = 1U;
    assert(STEPPER_AdvanceRamp(&stepper_move.ramp));
    assert(stepper_move.ramp.state == STOP);

    /* Check the first AVR446 acceleration delay against its expected value. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    const int32_t initial_delay = stepper_move.ramp.step_delay;

    stepper_move.ramp.step_count = 1U;
    assert(STEPPER_AdvanceRamp(&stepper_move.ramp));

    assert(stepper_move.ramp.step_delay ==
           initial_delay - (2 * initial_delay / 5));


    /* A short move should accelerate and then decelerate before stopping. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    int32_t previous_delay = stepper_move.ramp.step_delay;

    for (uint16_t i = 1U; i <= 10U; i++) {
        stepper_move.ramp.step_count = i;
        assert(STEPPER_AdvanceRamp(&stepper_move.ramp));

        if (i <= 5U)
            assert(stepper_move.ramp.step_delay < previous_delay);
        else if (i < 10U)
            assert(stepper_move.ramp.step_delay > previous_delay);

        previous_delay = stepper_move.ramp.step_delay;
    }

    /* A longer move should reach RUN and hold the minimum delay. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, 0, 0, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));

    for (uint16_t i = 1U; i <= 200U; i++) {
        stepper_move.ramp.step_count = i;
        assert(STEPPER_AdvanceRamp(&stepper_move.ramp));

        if (i == 100U)
            assert(stepper_move.ramp.state == RUN);

        if (stepper_move.ramp.state == RUN)
            assert(stepper_move.ramp.step_delay == stepper_move.ramp.min_delay);
    }

    assert(stepper_move.ramp.state == STOP);


    /* Check normal direction outputs and the X direction-invert setting. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                            6250000U, &stepper_move));

    LATFSET = LATFCLR = LATBSET = LATBCLR = LATCSET = LATCCLR = 0U;

    assert(STEPPER_SetDirections(&stepper_move, 0U));
    assert(LATFCLR != 0U && LATFSET == 0U);  // X: positive, low
    assert(LATBSET != 0U && LATBCLR == 0U);  // Y: negative, high
    assert(LATCCLR != 0U && LATCSET == 0U);  // Z: positive, low

    LATFSET = LATFCLR = LATBSET = LATBCLR = LATCSET = LATCCLR = 0U;

    assert(STEPPER_SetDirections(&stepper_move, bit(AXIS_X)));
    assert(LATFSET != 0U && LATFCLR == 0U);  // X inverted
    assert(LATBSET != 0U && LATBCLR == 0U);  // Y unchanged
    assert(LATCCLR != 0U && LATCSET == 0U);  // Z unchanged

    /* A step advances the ramp and programs Timer2/3 with delay minus one. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    tmr23_period = 0U;
    previous_delay = stepper_move.ramp.step_delay;

    core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US;

    tmr23_callback(0U, tmr23_context);

    assert(stepper_move.ramp.step_count == 1U);
    assert(stepper_move.ramp.step_delay < previous_delay);
    assert(tmr23_period == (uint32_t)stepper_move.ramp.step_delay - 1U);

    tmr4_callback(0U, tmr4_context);

    /*
     * If another step arrives while Timer4 is active, stop Timer2/3 and
     * raise an alarm without counting or starting a second pulse.
     */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));
    
    tmr23_stop_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    cnc_runtime.position_steps[AXIS_X] = 0;
    
    core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US;

    tmr23_callback(0U, tmr23_context);  // First pulse
    tmr23_callback(0U, tmr23_context);  // Previous pulse still active
    
    assert(tmr23_stop_count == 1U);
    assert(tmr4_start_count == 1U);
    assert(tmr4_stop_count == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 1);
    assert(stepper_move.interpolation.completed == 1U);
    assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));
    
    tmr4_callback(0U, tmr4_context);  // Finish the original pulse
    assert(tmr4_stop_count == 1U);

    /* A missed Timer2/3 compare stops further steps and reports an alarm. */
    (void)CNC_ExecuteTake(EXEC_ALARM);
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                               6250000U, &stepper_move));
    tmr23_period_success = false;
    TMR23_Start();
    core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US;
    tmr23_callback(0U, tmr23_context);
    assert(!TMR23_IsRunning());
    assert(TMR4_IsRunning());
    assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));
    tmr4_callback(0U, tmr4_context);
    assert(!TMR4_IsRunning());
    tmr23_period_success = true;

    /* Startup must not configure Timer4 while either timer is running. */
    cnc_runtime.state = STATE_CYCLE;
    (void)CNC_ExecuteTake(EXEC_ALARM);
    cnc_runtime.pulse_period = 12U;
    tmr4_period = 0U;
    
    TMR23_Start();
    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);
    TMR23_Stop();
    
    TMR4_Start();
    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);
    TMR4_Stop();

    /* Startup applies the cached pulse period and direction inversion. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));
    
    settings.step_direction_invert = bit(AXIS_X);
    LATFSET = LATFCLR = LATBSET = LATBCLR = LATCSET = LATCCLR = 0U;
    
    assert(!STEPPER_StartMove());  // Temporary: startup isn't complete yet
    assert(tmr4_period == 12U);

    assert(LATFSET != 0U );  // X inverted
    assert(LATBSET != 0U && LATBCLR == 0U);  // Y negative
    assert(LATCCLR != 0U && LATCSET == 0U);  // Z positive
    
    /* An invalid direction must be rejected before Timer4 is configured. */
    stepper_move.direction[AXIS_X] = 0;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);

    /* A valid initial delay sets Timer2/3; a one-tick delay is rejected. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));
    
    tmr23_period = 0U;
    assert(!STEPPER_StartMove());  // Still incomplete
    assert(tmr23_period == (uint32_t)stepper_move.ramp.step_delay - 1U);
    
    stepper_move.ramp.step_delay = 1;
    tmr23_period = 0U;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());
    assert(tmr23_period == 0U);
    assert(tmr4_period == 0U);

    /* Less than 5 us low must alarm without advancing position or interpolation. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
        6250000U, &stepper_move));
        
    tmr23_stop_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    cnc_runtime.position_steps[AXIS_X] = 0;
    cnc_runtime.step_low_started = 1000U;
    
    core_timer_count = cnc_runtime.step_low_started
    + (CORE_TIMER_FREQUENCY / 1000000U)
    * STEPPER_MIN_STEP_LOW_US - 1U;
    
    tmr23_callback(0U, tmr23_context);
    
    assert(tmr23_stop_count == 1U);
    assert(tmr4_start_count == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);
    assert(stepper_move.interpolation.completed == 0U);
    assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));

    /* Timer4 clears STEP outputs and records the low-time start count. */
    cnc_runtime.step_low_started = 0U;
    core_timer_count = 2000U;
    LATDCLR = LATFCLR = 0U;

    TMR4_Start();
    tmr4_callback(0U, tmr4_context);

    assert(LATDCLR != 0U);
    assert(LATFCLR != 0U);
    assert(cnc_runtime.step_low_started == 2000U);
    
    /* Exactly 5 us low permits the next pulse in the simulated timer. */
    (void)CNC_ExecuteTake(EXEC_ALARM);
    TMR23_Start();

    core_timer_count = cnc_runtime.step_low_started
                        + (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US;

    tmr23_callback(0U, tmr23_context);

    assert(tmr4_start_count == 2U);
    assert(cnc_runtime.position_steps[AXIS_X] == 1);
    assert(stepper_move.interpolation.completed == 1U);
    assert(!bit_istrue(cnc_runtime.execute, EXEC_ALARM));

    tmr4_callback(0U, tmr4_context);

    /* Exactly 5 us must also be accepted across the core-timer rollover. */
    cnc_runtime.step_low_started = UINT32_MAX - 1U;
    core_timer_count = (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US - 2U;

    tmr23_callback(0U, tmr23_context);

    assert(tmr4_start_count == 3U);
    assert(cnc_runtime.position_steps[AXIS_X] == 2);
    assert(stepper_move.interpolation.completed == 2U);
    assert(!bit_istrue(cnc_runtime.execute, EXEC_ALARM));

    tmr4_callback(0U, tmr4_context);

    /* Startup clears STEP and records a fresh low-time count for the first pulse. */
    TMR23_Stop();
    LATDCLR = LATFCLR = 0U;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = 3000U;

    assert(!STEPPER_StartMove());  // Still incomplete
    assert(LATDCLR != 0U);
    assert(LATFCLR != 0U);
    assert(cnc_runtime.step_low_started == 3000U);

    /* A first pulse arriving just before 5 us must stop and alarm. */
    TMR23_Start();

    core_timer_count = cnc_runtime.step_low_started
                        + (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US - 1U;

    tmr23_callback(0U, tmr23_context);

    assert(!TMR23_IsRunning());
    assert(tmr4_start_count == 3U);
    assert(cnc_runtime.position_steps[AXIS_X] == 2);
    assert(stepper_move.interpolation.completed == 2U);
    assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));

    /* A simulated retry at exactly 5 us is accepted; this is not alarm recovery. */
            (void)CNC_ExecuteTake(EXEC_ALARM);
    TMR23_Start();
    core_timer_count++;

    tmr23_callback(0U, tmr23_context);

    assert(tmr4_start_count == 4U);
    assert(cnc_runtime.position_steps[AXIS_X] == 3);
    assert(stepper_move.interpolation.completed == 3U);
    assert(!bit_istrue(cnc_runtime.execute, EXEC_ALARM));

    tmr4_callback(0U, tmr4_context);

    /* Less than 5 us must still be rejected across the core-timer rollover. */
    cnc_runtime.step_low_started = UINT32_MAX - 1U;
    core_timer_count = (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US - 3U;

    tmr23_callback(0U, tmr23_context);

    assert(!TMR23_IsRunning());
    assert(tmr4_start_count == 4U);
    assert(cnc_runtime.position_steps[AXIS_X] == 3);
    assert(stepper_move.interpolation.completed == 3U);
    assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));

    /* A Timer4 settings fault must prevent startup configuration. */
    (void)CNC_ExecuteTake(EXEC_ALARM);
    bit_true(cnc_runtime.settings_flags, SETTINGS_TIMER_FAULT);
    tmr4_period = 0U;
    cnc_runtime.step_low_started = 0U;

    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);
    assert(cnc_runtime.step_low_started == 0U);

    bit_false(cnc_runtime.settings_flags, SETTINGS_TIMER_FAULT);

    /* The approved default-pulse fallback must not block configuration. */
    (void)CNC_ExecuteTake(EXEC_ALARM);
    bit_true(cnc_runtime.settings_flags, SETTINGS_PULSE_DEFAULTED);
    tmr4_period = 0U;
    core_timer_count = 4000U;

    assert(!STEPPER_StartMove());  // Still incomplete
    assert(tmr4_period == cnc_runtime.pulse_period);
    assert(cnc_runtime.step_low_started == 4000U);

    bit_false(cnc_runtime.settings_flags, SETTINGS_PULSE_DEFAULTED);

    /* A zero cached pulse period indicates startup is not ready. */
    cnc_runtime.pulse_period = 0U;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = 5000U;

    assert(!STEPPER_StartMove());
    assert(cnc_runtime.step_low_started == 0U);

    cnc_runtime.pulse_period = 12U;

    /* A completed move has no remaining steps and must not be configured. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    stepper_move.interpolation.completed =
        stepper_move.interpolation.master_steps;
    tmr4_period = 0U;

    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);

    /* A stopped ramp must be prepared again before starting remaining steps. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                            6250000U, &stepper_move));

    stepper_move.ramp.state = STOP;
    tmr4_period = 0U;

    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);
    
    /* At 6.25 MHz, 31 ticks is below 5 us and 32 ticks is above it. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    stepper_move.ramp.step_delay = 2;
    tmr4_period = 0U;

    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);

    stepper_move.ramp.step_delay = 31;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);

    stepper_move.ramp.step_delay = 32;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());  // Still incomplete
    assert(tmr4_period == cnc_runtime.pulse_period);

    /* A 2 us pulse needs at least 45 Timer2/3 ticks for nominal high plus low. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    stepper_move.ramp.min_delay = 44;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);

    stepper_move.ramp.min_delay = 45;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());  // Still incomplete
    assert(tmr4_period == cnc_runtime.pulse_period);

    /* A 10 us pulse increases the nominal minimum interval to 95 ticks. */
    cnc_runtime.pulse_period = 62U;

    stepper_move.ramp.min_delay = 94;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);

    stepper_move.ramp.min_delay = 95;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());  // Still incomplete
    assert(tmr4_period == 62U);

    cnc_runtime.pulse_period = 12U;

    /* The maximum 255 us pulse increases the nominal minimum to 1626 ticks. */
    cnc_runtime.pulse_period = 1593U;

    stepper_move.ramp.min_delay = 1625;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);

    stepper_move.ramp.min_delay = 1626;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());  // Still incomplete
    assert(tmr4_period == 1593U);

    cnc_runtime.pulse_period = 12U;

    cnc_runtime.state = STATE_ALARM;
    tmr4_period = 0U;

    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);

    cnc_runtime.state = STATE_CYCLE;

    /* Check mode and Hold must not configure a move. */
    cnc_runtime.state = STATE_CHECK_MODE;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);

    cnc_runtime.state = STATE_HOLD;
    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);

    cnc_runtime.state = STATE_CYCLE;

    /* Jog and Homing may configure a prepared move. */
    cnc_runtime.state = STATE_JOG;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());  // Still incomplete
    assert(tmr4_period == cnc_runtime.pulse_period);

    cnc_runtime.state = STATE_HOMING;
    tmr4_period = 0U;
    assert(!STEPPER_StartMove());  // Still incomplete
    assert(tmr4_period == cnc_runtime.pulse_period);

    cnc_runtime.state = STATE_CYCLE;

    /* A pending alarm must block startup without consuming the event. */
    CNC_ExecuteSet(EXEC_ALARM);
    tmr4_period = 0U;

    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);
    assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));

    (void)CNC_ExecuteTake(EXEC_ALARM);

    /* A pending reset must block startup without consuming the event. */
    CNC_ExecuteSet(EXEC_RESET);
    tmr4_period = 0U;

    assert(!STEPPER_StartMove());
    assert(tmr4_period == 0U);
    assert(bit_istrue(cnc_runtime.execute, EXEC_RESET));

    (void)CNC_ExecuteTake(EXEC_RESET);

    /* Stopping a move must let an active Timer4 pulse finish. */
    tmr23_stop_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    TMR23_Start();
    TMR4_Start();

    STEPPER_StopMove();

    assert(!TMR23_IsRunning());
    assert(tmr23_stop_count == 1U);
    assert(TMR4_IsRunning());
    assert(tmr4_stop_count == 0U);

    tmr4_callback(0U, tmr4_context);
    assert(!TMR4_IsRunning());

     /* A pending reset must stop the next step without consuming reset. */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                               6250000U, &stepper_move));

    tmr23_stop_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    cnc_runtime.position_steps[AXIS_X] = 0;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = 1000U;

    TMR23_Start();
    CNC_ExecuteSet(EXEC_RESET);
    tmr23_callback(0U, tmr23_context);

    assert(!TMR23_IsRunning());
    assert(tmr4_start_count == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);
    assert(stepper_move.interpolation.completed == 0U);
    assert(bit_istrue(cnc_runtime.execute, EXEC_RESET));

    (void)CNC_ExecuteTake(EXEC_RESET);

    /* A pending alarm must also stop the next step without consuming it. */
    tmr23_stop_count = 0U;
    TMR23_Start();
    CNC_ExecuteSet(EXEC_ALARM);
    tmr23_callback(0U, tmr23_context);

    assert(!TMR23_IsRunning());
    assert(tmr4_start_count == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);
    assert(stepper_move.interpolation.completed == 0U);
    assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));

    (void)CNC_ExecuteTake(EXEC_ALARM);


    /* Reset stops new steps but lets an active pulse finish. */
    tmr23_stop_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;

    TMR23_Start();
    TMR4_Start();
    CNC_ExecuteSet(EXEC_RESET);
    tmr23_callback(0U, tmr23_context);

    assert(!TMR23_IsRunning());
    assert(TMR4_IsRunning());
    assert(tmr4_stop_count == 0U);
    assert(stepper_move.interpolation.completed == 0U);
    assert(bit_istrue(cnc_runtime.execute, EXEC_RESET));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));

    tmr4_callback(0U, tmr4_context);
    assert(!TMR4_IsRunning());
    (void)CNC_ExecuteTake(EXEC_RESET);

    /* Feed hold begins deceleration without interrupting the STEP pulse. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, -100, 60, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));

    cnc_runtime.state = STATE_CYCLE;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;

    TMR23_Start();

    for (uint16_t i = 0U; i < 20U; i++) {
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);
        tmr4_callback(0U, tmr4_context);
    }

    assert(stepper_move.ramp.state == ACCEL);
    assert(stepper_move.interpolation.completed == 20U);

    previous_delay = stepper_move.ramp.step_delay;
    CNC_ExecuteSet(EXEC_FEED_HOLD);
    cnc_runtime.state = STATE_HOLD;

    core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US;
    tmr23_callback(0U, tmr23_context);

    assert(stepper_move.ramp.state == DECEL);
    assert(bit_istrue(stepper_move.flags, STEPPER_HOLD_ACTIVE));
    assert(stepper_move.ramp.step_delay > previous_delay);
    assert(stepper_move.interpolation.completed == 21U);
    assert(TMR23_IsRunning());
    assert(TMR4_IsRunning());
    assert(bit_isfalse(cnc_runtime.execute, EXEC_FEED_HOLD));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));

    tmr4_callback(0U, tmr4_context);

    /* A repeated hold must not restart deceleration or signal completion. */
    previous_delay = stepper_move.ramp.step_delay;
    CNC_ExecuteSet(EXEC_FEED_HOLD);
    core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US;
    tmr23_callback(0U, tmr23_context);
    assert(stepper_move.ramp.state == DECEL);
    assert(stepper_move.ramp.step_delay > previous_delay);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_FEED_HOLD));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_CYCLE_STOP));
    assert(TMR23_IsRunning());
    assert(TMR4_IsRunning());
    tmr4_callback(0U, tmr4_context);

    /* Continue decelerating until the step timer stops. */
    for (uint16_t i = 0U; i < 200U && TMR23_IsRunning(); i++) {
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);

        if (TMR23_IsRunning()) {
            assert(TMR4_IsRunning());
            tmr4_callback(0U, tmr4_context);
        }
    }

    assert(!TMR23_IsRunning());
    assert(stepper_move.ramp.state == STOP);
    assert(stepper_move.interpolation.completed <
           stepper_move.interpolation.master_steps);
    assert(bit_istrue(stepper_move.flags, STEPPER_HOLD_ACTIVE));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));

    /* Completion is reported only after the final pulse ends. */
    assert(TMR4_IsRunning());
    assert(bit_isfalse(cnc_runtime.execute, EXEC_CYCLE_STOP));
    tmr4_callback(0U, tmr4_context);
    assert(bit_istrue(cnc_runtime.execute, EXEC_CYCLE_STOP));
    (void)CNC_ExecuteTake(EXEC_CYCLE_STOP);

    /* Feed hold begins deceleration while running at constant speed. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, -100, 60, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));

    cnc_runtime.state = STATE_CYCLE;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    TMR23_Start();

    for (uint16_t i = 0U; i < 80U; i++) {
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);
        tmr4_callback(0U, tmr4_context);
    }

    assert(stepper_move.ramp.state == RUN);
    previous_delay = stepper_move.ramp.step_delay;
    CNC_ExecuteSet(EXEC_FEED_HOLD);

    core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US;
    tmr23_callback(0U, tmr23_context);

    assert(stepper_move.ramp.state == DECEL);
    assert(stepper_move.ramp.step_delay > previous_delay);
    assert(bit_istrue(stepper_move.flags, STEPPER_HOLD_ACTIVE));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_FEED_HOLD));
    assert(TMR23_IsRunning());
    assert(TMR4_IsRunning());
    tmr4_callback(0U, tmr4_context);

    /* Timer4 ends the final pulse just before Timer3 stops mid-move. */
    tmr4_preempt_stop = true;
    for (uint16_t i = 0U; i < 200U && TMR23_IsRunning(); i++) {
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);

        if (TMR23_IsRunning())
            tmr4_callback(0U, tmr4_context);
    }

    assert(!TMR23_IsRunning());
    assert(stepper_move.ramp.state == STOP);
    assert(stepper_move.interpolation.completed <
           stepper_move.interpolation.master_steps);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
    assert(!tmr4_preempt_stop);
    assert(!TMR4_IsRunning());
    assert(bit_istrue(cnc_runtime.execute, EXEC_CYCLE_STOP));
    (void)CNC_ExecuteTake(EXEC_CYCLE_STOP);

    /* Feed hold during planned deceleration keeps the existing ramp. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, -100, 60, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));

    cnc_runtime.state = STATE_CYCLE;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    TMR23_Start();

    for (uint16_t i = 0U; i < 160U; i++) {
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);
        tmr4_callback(0U, tmr4_context);
    }

    assert(stepper_move.ramp.state == DECEL);
    previous_delay = stepper_move.ramp.step_delay;
    CNC_ExecuteSet(EXEC_FEED_HOLD);

    core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US;
    tmr23_callback(0U, tmr23_context);

    assert(stepper_move.ramp.state == DECEL);
    assert(stepper_move.ramp.step_delay > previous_delay);
    assert(bit_istrue(stepper_move.flags, STEPPER_HOLD_ACTIVE));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_FEED_HOLD));
    tmr4_callback(0U, tmr4_context);

    for (uint16_t i = 0U; i < 200U && TMR23_IsRunning(); i++) {
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);

        if (TMR23_IsRunning())
            tmr4_callback(0U, tmr4_context);
    }

    assert(!TMR23_IsRunning());
    assert(stepper_move.ramp.state == STOP);
    assert(stepper_move.interpolation.completed ==
           stepper_move.interpolation.master_steps);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
    assert(TMR4_IsRunning());
    assert(bit_isfalse(cnc_runtime.execute, EXEC_CYCLE_STOP));
    tmr4_callback(0U, tmr4_context);
    assert(bit_istrue(cnc_runtime.execute, EXEC_CYCLE_STOP));
    (void)CNC_ExecuteTake(EXEC_CYCLE_STOP);

    /* Feed hold at the planned deceleration boundary. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, -100, 60, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));

    cnc_runtime.state = STATE_CYCLE;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    TMR23_Start();

    for (uint16_t i = 0U; i < 149U; i++) {
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);
        tmr4_callback(0U, tmr4_context);
    }

    assert(stepper_move.ramp.state == RUN);
    assert(stepper_move.interpolation.completed + 1U ==
           stepper_move.ramp.decel_start);

    CNC_ExecuteSet(EXEC_FEED_HOLD);
    core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US;
    tmr23_callback(0U, tmr23_context);

    assert(stepper_move.ramp.state == DECEL);
    assert(stepper_move.ramp.accel_count == stepper_move.ramp.decel_val);
    assert(bit_istrue(stepper_move.flags, STEPPER_HOLD_ACTIVE));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_FEED_HOLD));
    assert(TMR23_IsRunning());
    assert(TMR4_IsRunning());
    tmr4_callback(0U, tmr4_context);

    /* Timer4 ends the final pulse before Timer3 stops at the move boundary. */
    tmr4_preempt_stop = true;
    for (uint16_t i = 0U; i < 200U && TMR23_IsRunning(); i++) {
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);

        if (TMR23_IsRunning())
            tmr4_callback(0U, tmr4_context);
    }

    assert(!TMR23_IsRunning());
    assert(stepper_move.ramp.state == STOP);
    assert(stepper_move.interpolation.completed ==
           stepper_move.interpolation.master_steps);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
    assert(!tmr4_preempt_stop);
    assert(!TMR4_IsRunning());
    assert(bit_istrue(cnc_runtime.execute, EXEC_CYCLE_STOP));
    (void)CNC_ExecuteTake(EXEC_CYCLE_STOP);

    /* A hold before the first step must not create a pulse. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, -100, 60, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));

    cnc_runtime.state = STATE_CYCLE;
    cnc_runtime.position_steps[AXIS_X] = 0;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = (CORE_TIMER_FREQUENCY / 1000000U)
                       * STEPPER_MIN_STEP_LOW_US;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    TMR23_Start();

    assert(bit_isfalse(cnc_runtime.execute, EXEC_CYCLE_STOP));
    CNC_ExecuteSet(EXEC_FEED_HOLD);
    tmr23_callback(0U, tmr23_context);

    assert(!TMR23_IsRunning());
    assert(!TMR4_IsRunning());
    assert(tmr4_start_count == 0U);
    assert(stepper_move.interpolation.completed == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);
    assert(stepper_move.ramp.state == STOP);
    assert(bit_istrue(stepper_move.flags, STEPPER_HOLD_ACTIVE));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_FEED_HOLD));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
    assert(bit_istrue(cnc_runtime.execute, EXEC_CYCLE_STOP));
    (void)CNC_ExecuteTake(EXEC_CYCLE_STOP);

    /* Reset during hold stops new steps but lets the pulse finish. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, -100, 60, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));

    cnc_runtime.state = STATE_CYCLE;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    TMR23_Start();

    for (uint16_t i = 0U; i < 20U; i++) {
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);
        tmr4_callback(0U, tmr4_context);
    }

    CNC_ExecuteSet(EXEC_FEED_HOLD);
    core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US;
    tmr23_callback(0U, tmr23_context);

    assert(bit_istrue(stepper_move.flags, STEPPER_HOLD_ACTIVE));
    assert(TMR4_IsRunning());

    CNC_ExecuteSet(EXEC_RESET);
    tmr23_callback(0U, tmr23_context);

    assert(!TMR23_IsRunning());
    assert(TMR4_IsRunning());
    assert(tmr4_start_count == 21U);
    assert(stepper_move.interpolation.completed == 21U);
    assert(bit_istrue(cnc_runtime.execute, EXEC_RESET));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));

    tmr4_callback(0U, tmr4_context);
    assert(!TMR4_IsRunning());
    assert(bit_isfalse(cnc_runtime.execute, EXEC_CYCLE_STOP));
    (void)CNC_ExecuteTake(EXEC_RESET);

    /* Simultaneous reset and hold must stop before any new step. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, -100, 60, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));

    cnc_runtime.state = STATE_CYCLE;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = (CORE_TIMER_FREQUENCY / 1000000U)
                       * STEPPER_MIN_STEP_LOW_US;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    TMR23_Start();

    CNC_ExecuteSet(EXEC_RESET | EXEC_FEED_HOLD);
    tmr23_callback(0U, tmr23_context);

    assert(!TMR23_IsRunning());
    assert(!TMR4_IsRunning());
    assert(tmr4_start_count == 0U);
    assert(stepper_move.interpolation.completed == 0U);
    assert(bit_isfalse(stepper_move.flags, STEPPER_HOLD_ACTIVE));
    assert(bit_istrue(cnc_runtime.execute, EXEC_RESET));
    assert(bit_istrue(cnc_runtime.execute, EXEC_FEED_HOLD));
    assert(bit_isfalse(cnc_runtime.execute, EXEC_CYCLE_STOP | EXEC_ALARM));
    (void)CNC_ExecuteTake(EXEC_RESET | EXEC_FEED_HOLD);

    /* Stop partway through a move and retain its interpolation state. */
#if defined(_A_PIN)
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, -100, 60, -40},
        1000.0, 10000.0, 6250000U, &stepper_move));
#else
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){200, -100, 60, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));
#endif
    previous_delay = stepper_move.ramp.step_delay;
    for (uint16_t i = 0U; i < AXIS_COUNT; i++)
        cnc_runtime.position_steps[i] = 0;
    cnc_runtime.state = STATE_CYCLE;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    TMR23_Start();

    for (uint16_t i = 0U; i < 20U; i++) {
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);
        assert(TMR4_IsRunning());
        tmr4_callback(0U, tmr4_context);
    }

    CNC_ExecuteSet(EXEC_FEED_HOLD);
    for (uint16_t i = 0U; i < 200U && TMR23_IsRunning(); i++) {
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);
        assert(TMR4_IsRunning());
        tmr4_callback(0U, tmr4_context);
    }

    assert(!TMR23_IsRunning());
    assert(stepper_move.ramp.state == STOP);
    assert(stepper_move.interpolation.completed <
           stepper_move.interpolation.master_steps);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
    assert(CNC_ExecuteTake(EXEC_CYCLE_STOP) == EXEC_CYCLE_STOP);
    cnc_runtime.state = STATE_HOLD;

    stepper_interpolation_t interpolation = stepper_move.interpolation;
    int32_t position_steps[AXIS_COUNT];
    for (uint16_t i = 0U; i < AXIS_COUNT; i++)
        position_steps[i] = cnc_runtime.position_steps[i];

    /* Reject unsafe preparation without disturbing the held move. */
    assert(!STEPPER_PrepareResume(NULL));
    cnc_runtime.state = STATE_CYCLE;
    assert(!STEPPER_PrepareResume(&stepper_move));
    cnc_runtime.state = STATE_HOLD;
    bit_false(stepper_move.flags, STEPPER_HOLD_ACTIVE);
    assert(!STEPPER_PrepareResume(&stepper_move));
    bit_true(stepper_move.flags, STEPPER_HOLD_ACTIVE);
    TMR23_Start();
    assert(!STEPPER_PrepareResume(&stepper_move));
    TMR23_Stop();
    TMR4_Start();
    assert(!STEPPER_PrepareResume(&stepper_move));
    TMR4_Stop();
    CNC_ExecuteSet(EXEC_RESET);
    assert(!STEPPER_PrepareResume(&stepper_move));
    assert(bit_istrue(cnc_runtime.execute, EXEC_RESET));
    (void)CNC_ExecuteTake(EXEC_RESET);
    CNC_ExecuteSet(EXEC_ALARM);
    assert(!STEPPER_PrepareResume(&stepper_move));
    assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));
    (void)CNC_ExecuteTake(EXEC_ALARM);
    CNC_ExecuteSet(EXEC_FEED_HOLD);
    assert(!STEPPER_PrepareResume(&stepper_move));
    assert(bit_istrue(cnc_runtime.execute, EXEC_FEED_HOLD));
    (void)CNC_ExecuteTake(EXEC_FEED_HOLD);
    stepper_move.acceleration = 0.0;
    assert(!STEPPER_PrepareResume(&stepper_move));
    stepper_move.acceleration = 10000.0;
    stepper_move.timer_frequency = 6250001U;
    assert(!STEPPER_PrepareResume(&stepper_move));
    stepper_move.timer_frequency = 6250000U;
    assert(stepper_move.ramp.state == STOP);
    assert(stepper_move.interpolation.completed == interpolation.completed);
    for (uint16_t i = 0U; i < AXIS_COUNT; i++)
        assert(cnc_runtime.position_steps[i] == position_steps[i]);

    /* Rebuild from rest; retrying preparation must be safe and idempotent. */
    assert(STEPPER_PrepareResume(&stepper_move));
    assert(STEPPER_PrepareResume(&stepper_move));
    assert(cnc_runtime.state == STATE_HOLD);
    assert(!TMR23_IsRunning() && !TMR4_IsRunning());
    assert(bit_istrue(stepper_move.flags, STEPPER_HOLD_ACTIVE));
    assert(stepper_move.ramp.state == ACCEL);
    assert(stepper_move.ramp.step_delay == previous_delay);
    assert(stepper_move.ramp.step_count == 0U);
    assert(stepper_move.ramp.accel_count == 0);
    assert(stepper_move.interpolation.master_axis == interpolation.master_axis);
    assert(stepper_move.interpolation.master_steps == interpolation.master_steps);
    assert(stepper_move.interpolation.completed == interpolation.completed);
    for (uint16_t i = 0U; i < AXIS_COUNT - 1U; i++) {
        assert(stepper_move.interpolation.follower_axis[i] == interpolation.follower_axis[i]);
        assert(stepper_move.interpolation.follower_steps[i] == interpolation.follower_steps[i]);
        assert(stepper_move.interpolation.error[i] == interpolation.error[i]);
    }

    /* A new hold before the first resumed step must not create a pulse. */
    bit_false(stepper_move.flags, STEPPER_HOLD_ACTIVE);
    cnc_runtime.state = STATE_CYCLE;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    TMR23_Start();
    CNC_ExecuteSet(EXEC_FEED_HOLD);
    tmr23_callback(0U, tmr23_context);
    assert(!TMR23_IsRunning() && !TMR4_IsRunning());
    assert(tmr4_start_count == 0U);
    assert(stepper_move.interpolation.completed == interpolation.completed);
    assert(bit_istrue(stepper_move.flags, STEPPER_HOLD_ACTIVE));
    assert(CNC_ExecuteTake(EXEC_CYCLE_STOP) == EXEC_CYCLE_STOP);
    cnc_runtime.state = STATE_HOLD;
    assert(STEPPER_PrepareResume(&stepper_move));

    /* Simulate resume and compare every step against the retained path. */
    uint8_t axes;
    bit_false(stepper_move.flags, STEPPER_HOLD_ACTIVE);
    cnc_runtime.state = STATE_CYCLE;
    TMR23_Start();
    for (uint16_t i = 0U; i < 80U; i++) {
        assert(STEPPER_InterpolationNext(&interpolation, &axes) ==
               STEPPER_INTERPOLATION_STEP);
        for (uint16_t j = 0U; j < AXIS_COUNT; j++) {
            if (bit_istrue(axes, bit(j)))
                position_steps[j] += stepper_move.direction[j];
        }
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);
        assert(TMR23_IsRunning() && TMR4_IsRunning());
        for (uint16_t j = 0U; j < AXIS_COUNT; j++)
            assert(cnc_runtime.position_steps[j] == position_steps[j]);
        tmr4_callback(0U, tmr4_context);
    }
    assert(stepper_move.ramp.state == RUN);

    /* A second hold uses the resumed ramp's count, not the original count. */
    CNC_ExecuteSet(EXEC_FEED_HOLD);
    for (uint16_t i = 0U; i < 200U && TMR23_IsRunning(); i++) {
        assert(STEPPER_InterpolationNext(&interpolation, &axes) ==
               STEPPER_INTERPOLATION_STEP);
        for (uint16_t j = 0U; j < AXIS_COUNT; j++) {
            if (bit_istrue(axes, bit(j)))
                position_steps[j] += stepper_move.direction[j];
        }
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);
        if (i == 0U)
            assert(stepper_move.ramp.state == DECEL);
        assert(TMR4_IsRunning());
        for (uint16_t j = 0U; j < AXIS_COUNT; j++)
            assert(cnc_runtime.position_steps[j] == position_steps[j]);
        tmr4_callback(0U, tmr4_context);
    }
    assert(!TMR23_IsRunning());
    assert(stepper_move.ramp.state == STOP);
    assert(stepper_move.interpolation.completed < interpolation.master_steps);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
    assert(CNC_ExecuteTake(EXEC_CYCLE_STOP) == EXEC_CYCLE_STOP);

    /* Reaccelerate again and finish without resetting the interpolation. */
    cnc_runtime.state = STATE_HOLD;
    assert(STEPPER_PrepareResume(&stepper_move));
    bit_false(stepper_move.flags, STEPPER_HOLD_ACTIVE);
    cnc_runtime.state = STATE_CYCLE;
    TMR23_Start();
    for (uint16_t i = 0U; i < 200U && TMR23_IsRunning(); i++) {
        assert(STEPPER_InterpolationNext(&interpolation, &axes) ==
               STEPPER_INTERPOLATION_STEP);
        for (uint16_t j = 0U; j < AXIS_COUNT; j++) {
            if (bit_istrue(axes, bit(j)))
                position_steps[j] += stepper_move.direction[j];
        }
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                            * STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);
        assert(TMR4_IsRunning());
        for (uint16_t j = 0U; j < AXIS_COUNT; j++)
            assert(cnc_runtime.position_steps[j] == position_steps[j]);
        tmr4_callback(0U, tmr4_context);
    }
    assert(!TMR23_IsRunning());
    assert(stepper_move.ramp.state == STOP);
    assert(interpolation.completed == interpolation.master_steps);
    assert(stepper_move.interpolation.completed == interpolation.completed);
    assert(cnc_runtime.position_steps[AXIS_X] == 200);
    assert(cnc_runtime.position_steps[AXIS_Y] == -100);
    assert(cnc_runtime.position_steps[AXIS_Z] == 60);
#if defined(_A_PIN)
    assert(cnc_runtime.position_steps[AXIS_A] == -40);
#else
    assert(cnc_runtime.position_steps[AXIS_A] == 0);
#endif
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));

    /* A completed block must be handled by the planner, not resumed here. */
    cnc_runtime.state = STATE_HOLD;
    bit_true(stepper_move.flags, STEPPER_HOLD_ACTIVE);
    assert(!STEPPER_PrepareResume(&stepper_move));

    /* A hold before the original first step can be prepared from rest. */
    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){5, -3, 2, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));
    previous_delay = stepper_move.ramp.step_delay;
    cnc_runtime.state = STATE_CYCLE;
    cnc_runtime.step_low_started = 0U;
    core_timer_count = (CORE_TIMER_FREQUENCY / 1000000U)
                       * STEPPER_MIN_STEP_LOW_US;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    TMR23_Start();
    CNC_ExecuteSet(EXEC_FEED_HOLD);
    tmr23_callback(0U, tmr23_context);
    assert(!TMR23_IsRunning() && !TMR4_IsRunning());
    assert(CNC_ExecuteTake(EXEC_CYCLE_STOP) == EXEC_CYCLE_STOP);
    cnc_runtime.state = STATE_HOLD;
    assert(STEPPER_PrepareResume(&stepper_move));
    assert(stepper_move.interpolation.completed == 0U);
    assert(stepper_move.ramp.step_delay == previous_delay);
    assert(stepper_move.ramp.step_count == 0U);

    /* One remaining step needs a valid single-step ramp. */
    for (uint16_t i = 0U; i < 4U; i++) {
        assert(STEPPER_InterpolationNext(&stepper_move.interpolation, &axes) ==
               STEPPER_INTERPOLATION_STEP);
    }
    stepper_move.ramp.state = STOP;
    assert(STEPPER_PrepareResume(&stepper_move));
    assert(stepper_move.ramp.state == DECEL);
    assert(stepper_move.ramp.accel_count == -1);
    assert(stepper_move.ramp.step_count == 0U);
    bit_false(stepper_move.flags, STEPPER_HOLD_ACTIVE);
    cnc_runtime.state = STATE_CYCLE;
    TMR23_Start();
    core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U)
                        * STEPPER_MIN_STEP_LOW_US;
    tmr23_callback(0U, tmr23_context);
    assert(!TMR23_IsRunning());
    assert(TMR4_IsRunning());
    assert(stepper_move.ramp.state == STOP);
    assert(stepper_move.interpolation.completed == 5U);
    assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
    tmr4_callback(0U, tmr4_context);

    /* Compare nonzero-entry acceleration with the continuous trajectory. */
    const double entry_rates[] = {0.0, sqrt(200.0), 100.0, 1000.0, 1500.0, 60000.0};
    const uint32_t step_counts[] = {1U, 2U, 3U, 4U, 5U, 10U, 10000U};
    for (unsigned int i = 0U; i < sizeof(entry_rates) / sizeof(entry_rates[0]); i++) {
        for (unsigned int n = 0U; n < sizeof(step_counts) / sizeof(step_counts[0]); n++) {
            const double acceleration = 10000.0;
            const double entry_rate = entry_rates[i];
            const uint32_t steps = step_counts[n];
            const double exit_rate = sqrt(entry_rate * entry_rate + 2.0 * acceleration * steps);
            if (!KINEMATICS_PrepareRampWithBoundaryRates(
                    steps, exit_rate, entry_rate, exit_rate, acceleration, 6250000U, &ramp)) {
                fprintf(stderr, "Boundary ramp rejected: entry=%g, steps=%u\n",
                        entry_rate, steps);
                assert(false);
            }

            for (uint32_t j = 0U; j < steps; j++) {
                double start_rate = sqrt(entry_rate * entry_rate + 2.0 * acceleration * j);
                double end_rate = sqrt(entry_rate * entry_rate + 2.0 * acceleration * (j + 1U));
                double interval = 2.0 * 6250000.0 / (start_rate + end_rate);
                assert(fabs((double)ramp.step_delay - interval) <= fmax(1.0, interval * 0.01));
                ramp.step_count++;
                assert(STEPPER_AdvanceRamp(&ramp));
                if (j + 1U == steps)
                    assert(ramp.state == STOP);
                else
                    assert(ramp.state != STOP);
            }
        }
    }

    /* Check full-step and fractional acceleration-to-cruise transitions. */
    {
        const struct {
            double entry_rate;
            double acceleration;
            double accel_steps;
            uint32_t steps;
        } cases[] = {
            {0.0, 400000.0, 0.8, 80U},
            {0.0, 10000.0, 0.125, 1U},
            {0.0, 10000.0, 10.25, 30U},
            {100.0, 10000.0, 10.25, 30U},
            {1000.0, 10000.0, 4.0, 10U},
            {0.0, 10000.0, 10000.0, 10000U}
        };
        for (unsigned int i = 0U; i < sizeof(cases) / sizeof(cases[0]); i++) {
            double entry = cases[i].entry_rate;
            double accel = cases[i].acceleration;
            double nominal = sqrt(entry * entry + 2.0 * accel * cases[i].accel_steps);
            double boundary = (nominal - entry) * (nominal + entry) / (2.0 * accel);
            assert(KINEMATICS_PrepareRampWithBoundaryRates(
                cases[i].steps, nominal, entry, nominal, accel, 6250000U, &ramp));
            for (uint32_t j = 0U; j < cases[i].steps; j++) {
                double interval;
                if ((double)j >= boundary) {
                    interval = 6250000.0 / nominal;
                } else {
                    double start = sqrt(entry * entry + 2.0 * accel * j);
                    double end_position = fmin((double)j + 1.0, boundary);
                    double end = sqrt(entry * entry + 2.0 * accel * end_position);
                    interval = 6250000.0 *
                        (2.0 * (end_position - j) / (start + end) +
                         ((double)j + 1.0 - end_position) / nominal);
                }
                assert(fabs((double)ramp.step_delay - interval) <=
                       fmax(1.0, interval * 0.01));
                ramp.step_count++;
                assert(STEPPER_AdvanceRamp(&ramp));
                if (j + 1U == cases[i].steps)
                    assert(ramp.state == STOP);
                else if ((double)(j + 1U) >= ceil(boundary))
                    assert(ramp.state == RUN);
                else
                    assert(ramp.state == ACCEL);
            }
        }

    }

    /* Compare acceleration, cruise, and deceleration against their trajectory. */
    {
        const struct {
            double entry;
            double exit;
            double nominal;
            double acceleration;
            uint32_t steps;
        } cases[] = {
            {800.0, 0.0, 800.0, 400000.0, 80U},
            {1000.0, 0.0, 1000.0, 10000.0, 50U},
            {1000.0, 100.0, 1000.0, 10000.0, 100U},
            {100.0, 200.0, 500.0, 10000.0, 30U},
            {100.0, 200.0, 2000.0, 10000.0, 10U},
            {0.0, 100.0, 500.0, 10000.0, 10U},
            {100.0, 0.0, 200.0, 10000.0, 1U},
            {15000.0, 10.0, 15000.0, 10000.0, 12000U}
        };
        const unsigned int fixed_cases = sizeof(cases) / sizeof(cases[0]);
        uint32_t sample = 0x32734U;
        for (unsigned int i = 0U; i < fixed_cases + 256U; i++) {
            double entry;
            double exit;
            double nominal;
            double acceleration;
            uint32_t steps;
            if (i < fixed_cases) {
                entry = cases[i].entry;
                exit = cases[i].exit;
                nominal = cases[i].nominal;
                acceleration = cases[i].acceleration;
                steps = cases[i].steps;
            } else {
                sample = sample * 1664525U + 1013904223U;
                steps = 1U + sample % 2000U;
                sample = sample * 1664525U + 1013904223U;
                acceleration = 1.0 + (double)(sample % 1000000U) / 10.0;
                sample = sample * 1664525U + 1013904223U;
                double entry_virtual = (double)(sample % 10000U) / 64.0;
                sample = sample * 1664525U + 1013904223U;
                double exit_virtual = (double)(sample % 10000U) / 64.0;
                if (fabs(entry_virtual - exit_virtual) > steps)
                    continue;
                sample = sample * 1664525U + 1013904223U;
                double peak_virtual = fmax(entry_virtual, exit_virtual) +
                                      (double)(sample % 10000U) / 64.0;
                entry = sqrt(2.0 * acceleration * entry_virtual);
                exit = sqrt(2.0 * acceleration * exit_virtual);
                nominal = sqrt(2.0 * acceleration * peak_virtual);
            }
            double peak = fmin(nominal,
                               sqrt((entry * entry + exit * exit) / 2.0 +
                                    acceleration * steps));
            double accel_end = (peak * peak - entry * entry) / (2.0 * acceleration);
            double decel_start = steps -
                                 (peak * peak - exit * exit) / (2.0 * acceleration);
            assert(KINEMATICS_PrepareRampWithBoundaryRates(
                steps, nominal, entry, exit, acceleration,
                6250000U, &ramp));
            for (uint32_t j = 0U; j < steps; j++) {
                double position = j;
                double end = position + 1.0;
                double duration = 0.0;
                double phase_end = fmin(end, accel_end);
                if (position < phase_end) {
                    double start_rate = sqrt(entry * entry + 2.0 * acceleration * position);
                    double end_rate = sqrt(entry * entry + 2.0 * acceleration * phase_end);
                    duration += 2.0 * (phase_end - position) / (start_rate + end_rate);
                    position = phase_end;
                }
                phase_end = fmin(end, decel_start);
                if (position < phase_end) {
                    duration += (phase_end - position) / peak;
                    position = phase_end;
                }
                if (position < end) {
                    double start_rate = sqrt(exit * exit +
                        2.0 * acceleration * (steps - position));
                    double end_rate = sqrt(exit * exit +
                        2.0 * acceleration * (steps - end));
                    duration += 2.0 * (end - position) / (start_rate + end_rate);
                }
                double interval = duration * 6250000.0;
                if (fabs((double)ramp.step_delay - interval) > fmax(1.0, interval * 0.01)) {
                    fprintf(stderr, "Boundary profile case %u step %u: got %d expected %.9f\n",
                            i, j, ramp.step_delay, interval);
                    assert(false);
                }
                ramp.step_count++;
                if (!STEPPER_AdvanceRamp(&ramp)) {
                    fprintf(stderr, "Boundary advance failed: case %u step %u\n", i, j);
                    assert(false);
                }
                if (j + 1U == steps)
                    assert(ramp.state == STOP);
                else
                    assert(ramp.state != STOP);
            }
        }
    }

    assert(KINEMATICS_PrepareRampWithBoundaryRates(
        50U, 1000.0, 1000.0, 0.0, 10000.0, 6250000U, &ramp));
    ramp.step_count = 1U;
    ramp.decel_full_start = ramp.total_steps + 1U;
    int32_t unchanged_delay = ramp.step_delay;
    assert(!STEPPER_AdvanceRamp(&ramp));
    assert(ramp.state == DECEL && ramp.step_count == 1U);
    assert(ramp.step_delay == unchanged_delay);

    /* Timer callbacks consume queued waits and steps, confirming only fired events. */
    {
        stepper_move_t producer;
        int32_t steps[AXIS_COUNT] = {1000, -500, 250, 0};
        #if defined(_A_PIN)
        steps[AXIS_A] = -125;
        #endif
        assert(STEPPER_PrepareMove(axis, steps, 1000.0, 10000.0,
                                   6250000U, &producer));
        stepper_interpolation_t expected = producer.interpolation;
        uint32_t delay = (uint32_t)producer.ramp.step_delay;
        (void)CNC_ExecuteTake(UINT8_MAX);
        assert(segment_buffer_init(&segment_buffer));
        while (STEPPER_ServiceSegments(&segment_buffer, &producer, &delay)) {}
        tmr4_start_count = tmr4_stop_count = 0U;
        tmr23_running = false;
        cnc_runtime.state = STATE_CYCLE;
        for (unsigned int i = 0U; i < AXIS_COUNT; i++)
            cnc_runtime.position_steps[i] = 0;
        int32_t expected_position[AXIS_COUNT] = {0};
        uint32_t initial_ticks = 0U;
        assert(STEPPER_BufferedBegin(&initial_ticks));
        assert(initial_ticks > 0U);
        assert(!STEPPER_BufferedBegin(&initial_ticks));
        TMR23_Start();
        unsigned int steps_fired = 0U;
        for (unsigned int i = 0U; i < 80U; i++) {
            stepper_segment_result_t pending = segment_buffer.execution.pending;
            uint8_t expected_axes = 0U;
            if (pending == STEPPER_SEGMENT_STEP) {
                assert(STEPPER_InterpolationNext(&expected, &expected_axes) ==
                       STEPPER_INTERPOLATION_STEP);
                assert(expected_axes == segment_buffer.scheduled_axes);
                for (unsigned int axis_index = 0U; axis_index < AXIS_COUNT; axis_index++) {
                    if (bit_istrue(expected_axes, bit(axis_index)))
                        expected_position[axis_index] += producer.direction[axis_index];
                }
            } else {
                assert(pending == STEPPER_SEGMENT_WAIT);
            }
            LATDSET = LATFSET = 0U;
            core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U) *
                                STEPPER_MIN_STEP_LOW_US;
            tmr23_callback(0U, tmr23_context);
            assert(TMR23_IsRunning());
            assert(bit_isfalse(cnc_runtime.execute, EXEC_ALARM));
            assert(tmr23_period + 1U ==
                   segment_buffer.execution.scheduled.elapsed_ticks -
                   segment_buffer.execution.confirmed.elapsed_ticks);
            if (pending == STEPPER_SEGMENT_STEP) {
                assert(TMR4_IsRunning());
                assert((LATDSET != 0U) == bit_istrue(expected_axes, bit(AXIS_X)));
                for (unsigned int axis_index = 0U; axis_index < AXIS_COUNT; axis_index++)
                    assert(cnc_runtime.position_steps[axis_index] == expected_position[axis_index]);
                steps_fired++;
                tmr4_callback(0U, tmr4_context);
            } else {
                assert(!TMR4_IsRunning());
            }
            while (STEPPER_ServiceSegments(&segment_buffer, &producer, &delay)) {}
        }
        assert(steps_fired > 0U);
        uint32_t confirmed = segment_buffer.execution.confirmed.interpolation.completed;
        int32_t position = cnc_runtime.position_steps[AXIS_X];
        CNC_ExecuteSet(EXEC_RESET);
        tmr23_callback(0U, tmr23_context);
        assert(!TMR23_IsRunning());
        assert(segment_buffer.execution.confirmed.interpolation.completed == confirmed);
        assert(cnc_runtime.position_steps[AXIS_X] == position);
        STEPPER_StopMove();
        assert(bit_atomic_isfalse(segment_buffer.flags, STEPPER_BUFFER_ACTIVE));
        (void)CNC_ExecuteTake(EXEC_RESET);
    }

    /* A new block changes direction only after the previous pulse ends. */
    for (unsigned int scenario = 0U; scenario < 3U; scenario++) {
        stepper_move_t first;
        stepper_move_t second;
        assert(STEPPER_PrepareMoveWithBoundaryRates(
            axis, (const int32_t[AXIS_COUNT]){1, 0, 0, 0},
            1000.0, 1000.0, 1000.0, 10000.0, 6250000U, &first));
        assert(STEPPER_PrepareMoveWithBoundaryRates(
            axis, (const int32_t[AXIS_COUNT]){-1, 0, 0, 0},
            1000.0, 1000.0, 1000.0, 10000.0, 6250000U, &second));
        assert(segment_buffer_init(&segment_buffer));
        uint32_t first_delay = (uint32_t)first.ramp.step_delay;
        uint32_t second_delay = (uint32_t)second.ramp.step_delay;
        assert(STEPPER_PrepareSegment(&first, &first_delay, &segment));
        assert(segment_buffer_enqueue(&segment_buffer, &segment));
        assert(STEPPER_PrepareSegment(&second, &second_delay, &segment));
        assert(segment_buffer_enqueue(&segment_buffer, &segment));
        settings.step_direction_invert = 0U;
        assert(STEPPER_SetDirections(&first, settings.step_direction_invert));
        LATFSET = 0U;
        cnc_runtime.position_steps[AXIS_X] = 0;
        tmr4_start_count = tmr4_stop_count = 0U;
        core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U) *
                            STEPPER_MIN_STEP_LOW_US;
        uint32_t ticks;
        assert(STEPPER_BufferedBegin(&ticks));
        TMR23_Start();
        tmr4_preempt_start = scenario == 1U;
        tmr23_callback(0U, tmr23_context);
        assert(TMR23_IsRunning());
        assert(cnc_runtime.position_steps[AXIS_X] == 1);
        assert(__atomic_load_n(&segment_buffer.completed_blocks, __ATOMIC_ACQUIRE) == 1U);
        if (scenario != 1U) {
            assert(TMR4_IsRunning());
            assert(LATFSET == 0U);
            assert(bit_atomic_istrue(segment_buffer.flags,
                                     STEPPER_BUFFER_DIRECTION_PENDING));
            tmr4_callback(0U, tmr4_context);
        }
        assert(!TMR4_IsRunning());
        assert(LATFSET != 0U);
        assert(bit_atomic_isfalse(segment_buffer.flags,
                                  STEPPER_BUFFER_DIRECTION_PENDING));

        if (scenario != 2U)
            core_timer_count += (CORE_TIMER_FREQUENCY / 1000000U) *
                                STEPPER_MIN_STEP_LOW_US;
        tmr23_callback(0U, tmr23_context);
        assert(!TMR23_IsRunning());
        assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));
        if (scenario == 2U) {
            assert(cnc_runtime.position_steps[AXIS_X] == 1);
            assert(!TMR4_IsRunning());
        } else {
            assert(cnc_runtime.position_steps[AXIS_X] == 0);
            assert(TMR4_IsRunning());
            tmr4_callback(0U, tmr4_context);
        }
        STEPPER_StopMove();
        (void)CNC_ExecuteTake(EXEC_ALARM);
    }

    /* Running out of buffered events stops the timer and raises an alarm. */
    {
        stepper_move_t producer;
        assert(STEPPER_PrepareMove(axis, (const int32_t[AXIS_COUNT]){1, 0, 0, 0},
                                   10.0, 100.0, 6250000U, &producer));
        uint32_t delay = (uint32_t)producer.ramp.step_delay;
        assert(segment_buffer_init(&segment_buffer));
        assert(STEPPER_ServiceSegments(&segment_buffer, &producer, &delay));
        uint32_t ticks;
        assert(STEPPER_BufferedBegin(&ticks));
        assert(segment_buffer.execution.pending == STEPPER_SEGMENT_WAIT);
        TMR23_Start();
        tmr23_callback(0U, tmr23_context);
        assert(!TMR23_IsRunning());
        assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));
        STEPPER_StopMove();
        (void)CNC_ExecuteTake(EXEC_ALARM);
    }

    /* Until braking is integrated, hold stops this consumer with an alarm. */
    {
        stepper_move_t producer;
        assert(STEPPER_PrepareMove(axis, (const int32_t[AXIS_COUNT]){10, 0, 0, 0},
                                   1000.0, 10000.0, 6250000U, &producer));
        uint32_t delay = (uint32_t)producer.ramp.step_delay;
        assert(segment_buffer_init(&segment_buffer));
        assert(STEPPER_ServiceSegments(&segment_buffer, &producer, &delay));
        uint32_t ticks;
        assert(STEPPER_BufferedBegin(&ticks));
        uint32_t confirmed = segment_buffer.execution.confirmed.interpolation.completed;
        TMR23_Start();
        CNC_ExecuteSet(EXEC_FEED_HOLD);
        tmr23_callback(0U, tmr23_context);
        assert(!TMR23_IsRunning());
        assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));
        assert(segment_buffer.execution.confirmed.interpolation.completed == confirmed);
        STEPPER_StopMove();
        (void)CNC_ExecuteTake(EXEC_ALARM | EXEC_FEED_HOLD);
    }

    puts("Stepper move test passed");
    return 0;
}
