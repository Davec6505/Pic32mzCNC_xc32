#include "stepper.h"
#include "kinematics.h"

#include <math.h>
#include "pins.h"
#include "tmr23.h"
#include "tmr4.h"
#include "settings.h"
#include "coretimer.h"

stepper_move_t stepper_move;
segment_buffer_t segment_buffer;

static bool STEPPER_CalculateDelay(stepper_ramp_t* ramp);
static bool STEPPER_SetDirectionValues(const int8_t direction[AXIS_COUNT],
                                       uint8_t step_direction_invert);

static bool segment_buffer_reserve(segment_buffer_t* buffer,
                                   step_segment_t** slot,
                                   uint32_t* next_index)
{
    if (buffer == NULL || slot == NULL || next_index == NULL)
        return false;

    uint32_t write_index = __atomic_load_n(&buffer->write_index, __ATOMIC_RELAXED);
    uint32_t read_index = __atomic_load_n(&buffer->read_index, __ATOMIC_ACQUIRE);

    if (write_index >= SEGMENT_BUFFER_SIZE || read_index >= SEGMENT_BUFFER_SIZE)
        return false;

    uint32_t next = write_index + 1U;
    if (next == SEGMENT_BUFFER_SIZE)
        next = 0U;

    if (next == read_index)
        return false;

    *slot = &buffer->blocks[write_index];
    *next_index = next;
    return true;
}

static void segment_buffer_publish(segment_buffer_t* buffer, uint32_t next_index)
{
    __atomic_store_n(&buffer->write_index, next_index, __ATOMIC_RELEASE);
}

static bool segment_buffer_valid(const step_segment_t* segment)
{

    return segment != NULL &&
        segment->total_steps <= SEGMENT_STEP_CAPACITY &&
        segment->timer_frequency != 0U &&
        segment->timer_frequency == TMR23_FrequencyGet() &&
        segment->duration_ticks != 0U &&
        (uint64_t)segment->duration_ticks * 100U <= segment->timer_frequency;
}

bool segment_buffer_init(segment_buffer_t* buffer)
{
    if (buffer == NULL)
        return false;

    __atomic_store_n(&buffer->read_index, 0U, __ATOMIC_RELAXED);
    __atomic_store_n(&buffer->write_index, 0U, __ATOMIC_RELEASE);
    __atomic_store_n(&buffer->flags, 0U, __ATOMIC_RELEASE);
    __atomic_store_n(&buffer->completed_blocks, 0U, __ATOMIC_RELEASE);
    return true;
}

bool segment_buffer_enqueue(segment_buffer_t* buffer, const step_segment_t* segment)
{
    if (buffer == NULL || segment == NULL)
        return false;

    step_segment_t* slot;
    uint32_t next_index;

    if (!segment_buffer_reserve(buffer, &slot, &next_index))
        return false;

    stepper_segment_cursor_t validation;
    if (!STEPPER_SegmentBegin(segment, &validation))
        return false;

    *slot = *segment;
    segment_buffer_publish(buffer, next_index);
    return true;
}

bool segment_buffer_peek(const segment_buffer_t* buffer, const step_segment_t** segment)
{
    if (buffer == NULL || segment == NULL)
        return false;

    uint32_t read_index = __atomic_load_n(&buffer->read_index, __ATOMIC_RELAXED);
    uint32_t write_index = __atomic_load_n(&buffer->write_index, __ATOMIC_ACQUIRE);
    if (read_index >= SEGMENT_BUFFER_SIZE || write_index >= SEGMENT_BUFFER_SIZE ||
        read_index == write_index)
        return false;

    *segment = &buffer->blocks[read_index];
    return true;
}

bool segment_buffer_dequeue(segment_buffer_t* buffer)
{
    if (buffer == NULL)
        return false;

    uint32_t read_index = __atomic_load_n(&buffer->read_index, __ATOMIC_RELAXED);
    uint32_t write_index = __atomic_load_n(&buffer->write_index, __ATOMIC_ACQUIRE);
    if (read_index >= SEGMENT_BUFFER_SIZE || write_index >= SEGMENT_BUFFER_SIZE ||
        read_index == write_index)
        return false;

    uint32_t next = read_index + 1U;
    if (next == SEGMENT_BUFFER_SIZE)
        next = 0U;
    __atomic_store_n(&buffer->read_index, next, __ATOMIC_RELEASE);
    return true;
}

bool segment_buffer_count(const segment_buffer_t* buffer, uint8_t* count)
{
    if (buffer == NULL || count == NULL)
        return false;

    uint32_t read_index = __atomic_load_n(&buffer->read_index, __ATOMIC_ACQUIRE);
    uint32_t write_index = __atomic_load_n(&buffer->write_index, __ATOMIC_ACQUIRE);
    if (read_index >= SEGMENT_BUFFER_SIZE || write_index >= SEGMENT_BUFFER_SIZE)
        return false;
    if (write_index >= read_index)
        *count = (uint8_t)(write_index - read_index);
    else
        *count = (uint8_t)(SEGMENT_BUFFER_SIZE - read_index + write_index);
    return true;
}

bool STEPPER_SegmentBegin(const step_segment_t* segment,
                          stepper_segment_cursor_t* cursor)
{
    if (cursor == NULL || !segment_buffer_valid(segment) ||
        segment->remaining_delay == 0U)
        return false;

    for (unsigned int i = 0U; i < AXIS_COUNT; i++) {
        if (segment->direction[i] != 1 && segment->direction[i] != -1)
            return false;
    }

    #if !defined(_A_PIN)
    if (segment->interpolation.master_axis == AXIS_A)
        return false;
    for (unsigned int i = 0U; i < AXIS_COUNT - 1U; i++) {
        if (segment->interpolation.follower_axis[i] == AXIS_A &&
            segment->interpolation.follower_steps[i] != 0U)
            return false;
    }
    #endif

    stepper_interpolation_t interpolation = segment->interpolation;
    uint8_t axes;
    if (STEPPER_InterpolationNext(&interpolation, &axes) != STEPPER_INTERPOLATION_STEP)
        return false;
    #if !defined(_A_PIN)
    if (bit_istrue(axes, bit(AXIS_A)))
        return false;
    #endif
    for (unsigned int i = 0U; i < AXIS_COUNT - 1U; i++) {
        uint64_t progressed = (uint64_t)segment->interpolation.completed *
                              segment->interpolation.follower_steps[i];
        uint32_t remainder = (uint32_t)(progressed %
                                       segment->interpolation.master_steps);
        int64_t expected_error = 2 * ((int64_t)segment->interpolation.follower_steps[i] -
                                      segment->interpolation.master_steps + remainder);
        if (segment->interpolation.error[i] != expected_error)
            return false;
    }

    /* A valid Bresenham update preserves the checked error bounds. */
    if (segment->total_steps >
        segment->interpolation.master_steps - segment->interpolation.completed)
        return false;

    uint32_t elapsed = 0U;
    for (uint32_t i = 0U; i < segment->total_steps; i++) {
        uint32_t delay = segment->step_delays[i];
        if (delay == 0U || delay > segment->duration_ticks - elapsed ||
            (i == 0U && delay != segment->remaining_delay))
            return false;
        elapsed += delay;
    }
    if (segment->total_steps == 0U &&
        segment->duration_ticks >= segment->remaining_delay)
        return false;
    if (segment->total_steps ==
            segment->interpolation.master_steps - segment->interpolation.completed &&
        elapsed != segment->duration_ticks)
        return false;

    stepper_segment_cursor_t next = {
        .segment = segment,
        .interpolation = segment->interpolation,
        .step_index = 0U,
        .elapsed_ticks = 0U
    };
    *cursor = next;
    return true;
}

stepper_queue_result_t STEPPER_QueueSegmentBegin(
    const segment_buffer_t* buffer, stepper_segment_cursor_t* cursor)
{
    uint8_t count;
    if (buffer == NULL || cursor == NULL || !segment_buffer_count(buffer, &count))
        return STEPPER_QUEUE_ERROR;
    if (count == 0U)
        return STEPPER_QUEUE_EMPTY;

    const step_segment_t* segment;
    if (!segment_buffer_peek(buffer, &segment))
        return STEPPER_QUEUE_ERROR;

    stepper_segment_cursor_t next = {
        .segment = segment,
        .interpolation = segment->interpolation,
        .step_index = 0U,
        .elapsed_ticks = 0U
    };
    *cursor = next;
    return STEPPER_QUEUE_READY;
}

stepper_segment_result_t STEPPER_SegmentNext(stepper_segment_cursor_t* cursor,
                                             uint32_t* ticks, uint8_t* axes)
{
    if (cursor == NULL || ticks == NULL || axes == NULL || cursor->segment == NULL)
        return STEPPER_SEGMENT_ERROR;

    const step_segment_t* segment = cursor->segment;
    if (segment->total_steps > SEGMENT_STEP_CAPACITY ||
        cursor->step_index > segment->total_steps ||
        cursor->elapsed_ticks > segment->duration_ticks)
        return STEPPER_SEGMENT_ERROR;

    if (cursor->step_index < segment->total_steps) {
        uint32_t delay = segment->step_delays[cursor->step_index];
        if (delay == 0U || delay > segment->duration_ticks - cursor->elapsed_ticks)
            return STEPPER_SEGMENT_ERROR;
        stepper_interpolation_t interpolation = cursor->interpolation;
        uint8_t next_axes;
        if (STEPPER_InterpolationNext(&interpolation, &next_axes) !=
            STEPPER_INTERPOLATION_STEP)
            return STEPPER_SEGMENT_ERROR;
        #if !defined(_A_PIN)
        if (bit_istrue(next_axes, bit(AXIS_A)))
            return STEPPER_SEGMENT_ERROR;
        #endif
        cursor->interpolation = interpolation;
        cursor->step_index++;
        cursor->elapsed_ticks += delay;
        *ticks = delay;
        *axes = next_axes;
        return STEPPER_SEGMENT_STEP;
    }

    if (cursor->elapsed_ticks < segment->duration_ticks) {
        *ticks = segment->duration_ticks - cursor->elapsed_ticks;
        *axes = 0U;
        cursor->elapsed_ticks = segment->duration_ticks;
        return STEPPER_SEGMENT_WAIT;
    }
    return STEPPER_SEGMENT_COMPLETE;
}

stepper_queue_result_t STEPPER_ExecutionBegin(
    const segment_buffer_t* buffer, stepper_segment_execution_t* execution)
{
    if (execution == NULL)
        return STEPPER_QUEUE_ERROR;

    stepper_segment_cursor_t cursor;
    stepper_queue_result_t result = STEPPER_QueueSegmentBegin(buffer, &cursor);
    if (result != STEPPER_QUEUE_READY)
        return result;

    stepper_segment_execution_t next = {
        .confirmed = cursor,
        .scheduled = cursor,
        .pending = STEPPER_SEGMENT_COMPLETE
    };
    *execution = next;
    return STEPPER_QUEUE_READY;
}

stepper_segment_result_t STEPPER_ExecutionSchedule(
    stepper_segment_execution_t* execution, uint32_t* ticks, uint8_t* axes)
{
    if (execution == NULL || ticks == NULL || axes == NULL ||
        execution->pending != STEPPER_SEGMENT_COMPLETE)
        return STEPPER_SEGMENT_ERROR;

    stepper_segment_cursor_t scheduled = execution->confirmed;
    stepper_segment_result_t result = STEPPER_SegmentNext(&scheduled, ticks, axes);
    if (result == STEPPER_SEGMENT_STEP || result == STEPPER_SEGMENT_WAIT) {
        execution->scheduled = scheduled;
        execution->pending = result;
    }
    return result;
}

bool STEPPER_ExecutionConfirm(stepper_segment_execution_t* execution,
                              stepper_segment_result_t event)
{
    if (execution == NULL ||
        (event != STEPPER_SEGMENT_STEP && event != STEPPER_SEGMENT_WAIT) ||
        execution->pending != event)
        return false;

    execution->confirmed = execution->scheduled;
    execution->pending = STEPPER_SEGMENT_COMPLETE;
    return true;
}

static bool STEPPER_EmitPulse(uint8_t axes, const int8_t direction[AXIS_COUNT])
{
    for (unsigned int i = 0U; i < AXIS_COUNT; i++) {
        if (bit_istrue(axes, bit(i)) &&
            ((direction[i] != 1 && direction[i] != -1) ||
             (direction[i] == 1 && cnc_runtime.position_steps[i] == INT32_MAX) ||
             (direction[i] == -1 && cnc_runtime.position_steps[i] == INT32_MIN)))
            return false;
    }

    if (bit_istrue(axes, bit(AXIS_X))) StepX_Set();
    if (bit_istrue(axes, bit(AXIS_Y))) StepY_Set();
    if (bit_istrue(axes, bit(AXIS_Z))) StepZ_Set();
    #if defined(_A_PIN)
    if (bit_istrue(axes, bit(AXIS_A))) StepA_Set();
    #endif
    TMR4_Start();
    for (unsigned int i = 0U; i < AXIS_COUNT; i++) {
        if (bit_istrue(axes, bit(i)))
            cnc_runtime.position_steps[i] += direction[i];
    }
    return true;
}

bool STEPPER_BufferedBegin(uint32_t* ticks)
{
    if (ticks == NULL || TMR23_IsRunning() || TMR4_IsRunning() ||
        bit_atomic_istrue(segment_buffer.flags, STEPPER_BUFFER_ACTIVE) ||
        bit_atomic_istrue(cnc_runtime.execute,
                          EXEC_RESET | EXEC_ALARM | EXEC_FEED_HOLD))
        return false;

    stepper_segment_execution_t execution;
    if (STEPPER_ExecutionBegin(&segment_buffer, &execution) != STEPPER_QUEUE_READY)
        return false;

    uint32_t delay;
    uint8_t axes;
    stepper_segment_result_t result =
        STEPPER_ExecutionSchedule(&execution, &delay, &axes);
    if ((result != STEPPER_SEGMENT_STEP && result != STEPPER_SEGMENT_WAIT) ||
        delay < 2U)
        return false;

    segment_buffer.execution = execution;
    segment_buffer.scheduled_axes = axes;
    segment_buffer.direction_invert = SETTINGS_GetCurrent()->step_direction_invert;
    bit_atomic_true(segment_buffer.flags, STEPPER_BUFFER_ACTIVE);
    *ticks = delay;
    return true;
}

static bool STEPPER_ApplyBufferedDirection(segment_buffer_t* buffer)
{
    uint32_t previous = bit_atomic_false(buffer->flags,
                                        STEPPER_BUFFER_DIRECTION_PENDING);
    if (bit_isfalse(previous, STEPPER_BUFFER_DIRECTION_PENDING))
        return true;
    if (!STEPPER_SetDirectionValues(buffer->pending_direction,
                                    buffer->direction_invert))
        return false;
    cnc_runtime.step_low_started = CORETIMER_CounterGet();
    return true;
}

/* Returns CNC_FAULT_NONE, or the reason the next segment cannot follow. */
static uint8_t STEPPER_BufferedNextSegment(segment_buffer_t* buffer)
{
    stepper_interpolation_t previous = buffer->execution.confirmed.interpolation;
    int8_t direction[AXIS_COUNT];
    for (unsigned int i = 0U; i < AXIS_COUNT; i++)
        direction[i] = buffer->execution.confirmed.segment->direction[i];

    if (!segment_buffer_dequeue(buffer) ||
        STEPPER_ExecutionBegin(buffer, &buffer->execution) != STEPPER_QUEUE_READY)
        return CNC_FAULT_UNDERRUN;

    const step_segment_t* next = buffer->execution.confirmed.segment;
    const stepper_interpolation_t* interpolation = &next->interpolation;
    if (previous.completed == previous.master_steps) {
        if (interpolation->completed != 0U)
            return CNC_FAULT_SEQUENCE;

        bool direction_changed = false;
        for (unsigned int i = 0U; i < AXIS_COUNT; i++) {
            buffer->pending_direction[i] = next->direction[i];
            if (next->direction[i] != direction[i])
                direction_changed = true;
        }
        if (direction_changed) {
            uint32_t flags = bit_atomic_true(buffer->flags,
                                              STEPPER_BUFFER_DIRECTION_PENDING);
            if (bit_istrue(flags, STEPPER_BUFFER_DIRECTION_PENDING))
                return CNC_FAULT_DIRECTION;
            if (!TMR4_IsRunning() && !STEPPER_ApplyBufferedDirection(buffer))
                return CNC_FAULT_DIRECTION;
        }
        __atomic_fetch_add(&buffer->completed_blocks, 1U, __ATOMIC_RELEASE);
        return CNC_FAULT_NONE;
    }

    if (interpolation->master_axis != previous.master_axis ||
        interpolation->master_steps != previous.master_steps ||
        interpolation->completed != previous.completed)
        return CNC_FAULT_SEQUENCE;
    for (unsigned int i = 0U; i < AXIS_COUNT; i++) {
        if (next->direction[i] != direction[i])
            return CNC_FAULT_SEQUENCE;
    }
    for (unsigned int i = 0U; i < AXIS_COUNT - 1U; i++) {
        if (interpolation->follower_axis[i] != previous.follower_axis[i] ||
            interpolation->follower_steps[i] != previous.follower_steps[i] ||
            interpolation->error[i] != previous.error[i])
            return CNC_FAULT_SEQUENCE;
    }
    return CNC_FAULT_NONE;
}

static void STEPPER_BufferedFault(uint8_t code, uint32_t detail)
{
    TMR23_Stop();
    CNC_StepFault(code, detail);
}

static void STEPPER_BufferedTimerCallback(segment_buffer_t* buffer)
{
    if (bit_atomic_istrue(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM)) {
        TMR23_Stop();
        return;
    }

    stepper_segment_execution_t* execution = &buffer->execution;
    stepper_segment_result_t event = execution->pending;
    if (event == STEPPER_SEGMENT_STEP) {
        uint8_t axes = buffer->scheduled_axes;
        const step_segment_t* segment = execution->confirmed.segment;
        uint32_t low_ticks = (uint32_t)(CORETIMER_CounterGet() - cnc_runtime.step_low_started);
        if (segment == NULL || axes == 0U) {
            STEPPER_BufferedFault(CNC_FAULT_SEQUENCE, (uint32_t)event);
            return;
        }
        if (TMR4_IsRunning()) {
            STEPPER_BufferedFault(CNC_FAULT_PULSE_ACTIVE, TMR4_CounterGet());
            return;
        }
        if (bit_atomic_istrue(buffer->flags, STEPPER_BUFFER_DIRECTION_PENDING)) {
            STEPPER_BufferedFault(CNC_FAULT_DIRECTION, 0U);
            return;
        }
        if (low_ticks < (CORE_TIMER_FREQUENCY / 1000000U) * STEPPER_MIN_STEP_LOW_US) {
            STEPPER_BufferedFault(CNC_FAULT_LOW_TIME, low_ticks);
            return;
        }
        if (!STEPPER_EmitPulse(axes, segment->direction)) {
            STEPPER_BufferedFault(CNC_FAULT_EMIT, axes);
            return;
        }
    } else if (event != STEPPER_SEGMENT_WAIT) {
        STEPPER_BufferedFault(CNC_FAULT_SEQUENCE, (uint32_t)event);
        return;
    }

    if (!STEPPER_ExecutionConfirm(execution, event)) {
        STEPPER_BufferedFault(CNC_FAULT_SEQUENCE, (uint32_t)event);
        return;
    }

    uint32_t ticks;
    uint8_t axes;
    stepper_segment_result_t next = STEPPER_ExecutionSchedule(execution, &ticks, &axes);
    if (next == STEPPER_SEGMENT_COMPLETE) {
        const step_segment_t* finished = execution->confirmed.segment;
        uint8_t queued;
        if (finished->ends_at_rest && segment_buffer_count(buffer, &queued) &&
            queued <= 1U) {
            /* The ramp ended at rest and nothing else is queued: stop cleanly. */
            bool block_done = execution->confirmed.interpolation.completed ==
                              execution->confirmed.interpolation.master_steps;
            (void)segment_buffer_dequeue(buffer);
            if (block_done)
                __atomic_fetch_add(&buffer->completed_blocks, 1U, __ATOMIC_RELEASE);
            TMR23_Stop();
            if (!TMR4_IsRunning())
                bit_atomic_false(buffer->flags, STEPPER_BUFFER_ACTIVE |
                                                STEPPER_BUFFER_DIRECTION_PENDING);
            return;
        }
        uint8_t reason = STEPPER_BufferedNextSegment(buffer);
        if (reason != CNC_FAULT_NONE) {
            STEPPER_BufferedFault(reason, (buffer->read_index << 8) | buffer->write_index);
            return;
        }
        next = STEPPER_ExecutionSchedule(execution, &ticks, &axes);
    }
    if ((next != STEPPER_SEGMENT_STEP && next != STEPPER_SEGMENT_WAIT) || ticks < 2U) {
        STEPPER_BufferedFault(CNC_FAULT_SEQUENCE, ticks);
        return;
    }
    if (!TMR23_PeriodSet(ticks - 1U)) {
        STEPPER_BufferedFault(CNC_FAULT_DEADLINE, TMR23_CounterGet());
        return;
    }
    buffer->scheduled_axes = axes;
}

uint32_t STEPPER_MinimumStepInterval(void)
{
    uint32_t timer23_frequency = TMR23_FrequencyGet();
    uint32_t timer4_frequency = TMR4_FrequencyGet();

    if (timer23_frequency == 0U || timer4_frequency == 0U ||
        bit_istrue(cnc_runtime.settings_flags, SETTINGS_TIMER_FAULT) ||
        cnc_runtime.pulse_period == 0U)
        return 0U;

    uint64_t interval =
        (((uint64_t)cnc_runtime.pulse_period + 1U) * timer23_frequency
        + timer4_frequency - 1U) / timer4_frequency
        + ((uint64_t)STEPPER_MIN_STEP_LOW_US * timer23_frequency
        + 999999ULL) / 1000000ULL;
    return interval > UINT32_MAX ? 0U : (uint32_t)interval;
}

bool STEPPER_BufferedStart(void)
{
    uint32_t ticks;

    if (STEPPER_MinimumStepInterval() == 0U)
        return false;

    if (!STEPPER_BufferedBegin(&ticks))
        return false;

    const step_segment_t* segment = segment_buffer.execution.confirmed.segment;

    StepX_Clear();
    StepY_Clear();
    StepZ_Clear();
    #if defined(_A_PIN)
    StepA_Clear();
    #endif

    if (!STEPPER_SetDirectionValues(segment->direction, segment_buffer.direction_invert)) {
        bit_atomic_false(segment_buffer.flags, STEPPER_BUFFER_ACTIVE);
        return false;
    }

    cnc_runtime.step_low_started = CORETIMER_CounterGet();
    TMR4_PeriodSet(cnc_runtime.pulse_period);
    if (!TMR23_PeriodSet(ticks - 1U)) {
        bit_atomic_false(segment_buffer.flags, STEPPER_BUFFER_ACTIVE);
        return false;
    }
    TMR23_Start();
    return true;
}

bool STEPPER_BufferedIdle(void)
{
    return bit_atomic_isfalse(segment_buffer.flags, STEPPER_BUFFER_ACTIVE) &&
           !TMR23_IsRunning() && !TMR4_IsRunning();
}

uint32_t STEPPER_BufferedCompleted(void)
{
    return __atomic_load_n(&segment_buffer.completed_blocks, __ATOMIC_ACQUIRE);
}

static void STEPPER_Timer3Callback(uint32_t status, uintptr_t context){
    stepper_move_t* move = (stepper_move_t*)context;
    uint8_t axes = 0U;
    (void)status;

    if (bit_atomic_istrue(segment_buffer.flags, STEPPER_BUFFER_ACTIVE)) {
        STEPPER_BufferedTimerCallback(&segment_buffer);
        return;
    }

    if (move->interpolation.master_steps == 0U) {
        /* No buffered motion is active and no single move was prepared. */
        TMR23_Stop();
        CNC_StepFault(CNC_FAULT_INACTIVE, (uint32_t)segment_buffer.flags);
        return;
    }

    if (bit_istrue(cnc_runtime.execute, EXEC_RESET) || bit_istrue(cnc_runtime.execute, EXEC_ALARM)) {
        TMR23_Stop();
        return;
    }

    if (TMR4_IsRunning()) {
        TMR23_Stop();
        CNC_ExecuteSet(EXEC_ALARM);
        return;
    }

    if ((cnc_runtime.state == STATE_CYCLE || cnc_runtime.state == STATE_HOLD) &&
        move->ramp.step_count == 0U &&
        bit_istrue(cnc_runtime.execute, EXEC_FEED_HOLD)) {
        TMR23_Stop();

        if (move->interpolation.completed >= move->interpolation.master_steps ||
            (move->ramp.state != ACCEL &&
            move->ramp.state != RUN &&
            move->ramp.state != DECEL)) {
            CNC_ExecuteSet(EXEC_ALARM);
            return;
        }

        move->ramp.state = STOP;
        bit_atomic_true(move->flags, STEPPER_HOLD_ACTIVE);
        (void)CNC_ExecuteTake(EXEC_FEED_HOLD);
        if (bit_isfalse(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM))
            CNC_ExecuteSet(EXEC_CYCLE_STOP);
        return;
    }

    if ((uint32_t)(CORETIMER_CounterGet() - cnc_runtime.step_low_started)
        < (CORE_TIMER_FREQUENCY / 1000000U) * STEPPER_MIN_STEP_LOW_US) {
        TMR23_Stop();
        CNC_ExecuteSet(EXEC_ALARM);
        return;
    }

    switch(STEPPER_InterpolationNext(&move->interpolation, &axes)) {
        case STEPPER_INTERPOLATION_ERROR:
            // Handle error
            TMR23_Stop();
            CNC_ExecuteSet(EXEC_ALARM);
            break;
        case STEPPER_INTERPOLATION_COMPLETE:
            // Handle completion
            TMR23_Stop();
            break;
        case STEPPER_INTERPOLATION_STEP:
            if (!STEPPER_EmitPulse(axes, move->direction)) {
                TMR23_Stop();
                CNC_ExecuteSet(EXEC_ALARM);
                return;
            }
            move->ramp.step_count++;

            if ((cnc_runtime.state == STATE_CYCLE || cnc_runtime.state == STATE_HOLD) &&
                bit_istrue(cnc_runtime.execute, EXEC_FEED_HOLD) &&
                move->ramp.step_count < move->ramp.decel_start &&
                (move->ramp.state == ACCEL || move->ramp.state == RUN)) {
                if (move->ramp.state == ACCEL &&
                    move->ramp.accel_count > 0) {
                    move->ramp.accel_count = -move->ramp.accel_count - 1;
                    move->ramp.state = DECEL;
                } else if (move->ramp.state == RUN) {
                    if (move->ramp.decel_val >= 0 ||
                        move->ramp.decel_val == INT32_MIN) {
                        TMR23_Stop();
                        CNC_ExecuteSet(EXEC_ALARM);
                        break;
                    }
                    move->ramp.accel_count = move->ramp.decel_val - 1;
                    move->ramp.state = DECEL;
                }

                if (move->ramp.state == DECEL) {
                    move->ramp.remainder = 0;
                    bit_atomic_true(move->flags, STEPPER_HOLD_ACTIVE);
                    (void)CNC_ExecuteTake(EXEC_FEED_HOLD);
                }
            }

            if ((cnc_runtime.state == STATE_CYCLE || cnc_runtime.state == STATE_HOLD) &&
                move->ramp.state == DECEL &&
                bit_istrue(cnc_runtime.execute, EXEC_FEED_HOLD)) {
                if (move->ramp.accel_count >= 0) {
                    TMR23_Stop();
                    CNC_ExecuteSet(EXEC_ALARM);
                    break;
                }

                bit_atomic_true(move->flags, STEPPER_HOLD_ACTIVE);
                (void)CNC_ExecuteTake(EXEC_FEED_HOLD);
            }

            if ((cnc_runtime.state == STATE_CYCLE || cnc_runtime.state == STATE_HOLD) &&
                bit_istrue(cnc_runtime.execute, EXEC_FEED_HOLD) &&
                move->ramp.step_count >= move->ramp.decel_start &&
                (move->ramp.state == ACCEL || move->ramp.state == RUN)) {
                if (move->ramp.decel_val >= 0) {
                    TMR23_Stop();
                    CNC_ExecuteSet(EXEC_ALARM);
                    break;
                }

                bit_atomic_true(move->flags, STEPPER_HOLD_ACTIVE);
                (void)CNC_ExecuteTake(EXEC_FEED_HOLD);
            }

            if (!STEPPER_AdvanceRamp(&move->ramp)) {
                TMR23_Stop();
                CNC_ExecuteSet(EXEC_ALARM);
                break;
            }

            if (move->interpolation.completed == move->interpolation.master_steps ||
                move->ramp.state == STOP) {
                TMR23_Stop();
                if (move->ramp.state != STOP ||
                    (move->interpolation.completed != move->interpolation.master_steps &&
                     bit_atomic_isfalse(move->flags, STEPPER_HOLD_ACTIVE))) {
                    CNC_ExecuteSet(EXEC_ALARM);
                } else if ((cnc_runtime.state == STATE_CYCLE ||
                            cnc_runtime.state == STATE_HOLD) &&
                           bit_atomic_istrue(move->flags, STEPPER_HOLD_ACTIVE) &&
                           !TMR4_IsRunning() &&
                           bit_isfalse(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM)) {
                    /* Timer4 may have finished before Timer3 stopped. */
                    CNC_ExecuteSet(EXEC_CYCLE_STOP);
                }
                break;
            }

            if (move->ramp.step_delay < 2) {
                TMR23_Stop();
                CNC_ExecuteSet(EXEC_ALARM);
                break;
            }

            if (!TMR23_PeriodSet((uint32_t)move->ramp.step_delay - 1U)) {
                TMR23_Stop();
                CNC_ExecuteSet(EXEC_ALARM);
            }

            break;
    }


}

static void STEPPER_Timer4Callback(uint32_t status, uintptr_t context){
    (void)status;
    (void)context;
    TMR4_Stop();
    StepX_Clear();
    StepY_Clear();
    StepZ_Clear();
    #if defined(_A_PIN)
        StepA_Clear();
    #endif
    
    cnc_runtime.step_low_started = CORETIMER_CounterGet();

    if (bit_atomic_istrue(segment_buffer.flags, STEPPER_BUFFER_ACTIVE)) {
        if (!TMR23_IsRunning()) {
            bit_atomic_false(segment_buffer.flags, STEPPER_BUFFER_ACTIVE |
                                                  STEPPER_BUFFER_DIRECTION_PENDING);
        } else if (!STEPPER_ApplyBufferedDirection(&segment_buffer)) {
            TMR23_Stop();
            CNC_ExecuteSet(EXEC_ALARM);
        }
        return;
    }

    if ((cnc_runtime.state == STATE_CYCLE || cnc_runtime.state == STATE_HOLD) &&
        bit_atomic_istrue(stepper_move.flags, STEPPER_HOLD_ACTIVE) &&
        stepper_move.ramp.state == STOP &&
        !TMR23_IsRunning() &&
        bit_isfalse(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM)) {
        CNC_ExecuteSet(EXEC_CYCLE_STOP);
    }
    
}



void STEPPER_Initialize(void){
    TMR23_CallbackRegister(STEPPER_Timer3Callback, (uintptr_t)&stepper_move);
    TMR4_CallbackRegister(STEPPER_Timer4Callback, 0);
}



bool STEPPER_InterpolationInitialize(stepper_interpolation_t* interpolation, const E_AXIS axis[AXIS_COUNT],const uint32_t steps[AXIS_COUNT])
{
    if (interpolation == NULL || axis == NULL || steps == NULL)
        return false;

    stepper_interpolation_t next;
    next.master_steps = 0U;
    /** find the master axis and master steps */
    for (unsigned int i = 0U; i < AXIS_COUNT; i++) {
        // Check if the axis value is within the valid range
        if ((unsigned int)axis[i] >= AXIS_COUNT)
            return false;
        // Check if the axis is AXIS_A when _A_PIN is not defined
        #if !defined(_A_PIN)
            if (axis[i] == AXIS_A && steps[i] != 0U)
                return false;
        #endif
        // Check for duplicate axes
        for (unsigned int j = 0U; j < i; j++) {
            if (axis[i] == axis[j])
                return false;
        }
        // Update the master axis if this axis has more steps than the current master
        if (steps[i] > next.master_steps) {
            next.master_steps = steps[i];
            next.master_axis = axis[i];
        }
    }
    // should not have reached here if master steps is zero
    if (next.master_steps == 0U)
        return false;

    next.completed = 0U;

    unsigned int j = 0U;
    // Initialize follower axes and errors
    for (unsigned int i = 0U; i < AXIS_COUNT; i++) {
        if (axis[i] != next.master_axis) {
            next.follower_axis[j] = axis[i];
            next.follower_steps[j] = steps[i];
            next.error[j] = 2 * ((int64_t)steps[i] - next.master_steps);
            j++;
        }
    }

    *interpolation = next;
    return true;
}

/** Prepare a stepper move with the specified axis steps, step rate, acceleration, and timer frequency. */
bool STEPPER_PrepareMoveWithBoundaryRates(
    const E_AXIS axis[AXIS_COUNT],
    const int32_t axis_steps[AXIS_COUNT],
    double step_rate, double entry_step_rate, double exit_step_rate,
    double acceleration, uint32_t timer_frequency, stepper_move_t* move){

    if (axis == NULL || axis_steps == NULL || move == NULL)
        return false;

    stepper_move_t next = {0};
  
    uint32_t steps[AXIS_COUNT];

    for (uint16_t i = 0U; i < AXIS_COUNT; i++) {     
        steps[i] = axis_steps[i] < 0
            ? (uint32_t)(-(int64_t)axis_steps[i])
            : (uint32_t)axis_steps[i];
    }

    if (!STEPPER_InterpolationInitialize(&next.interpolation, axis, steps))
        return false;

    for (uint16_t i = 0U; i < AXIS_COUNT; i++)
        next.direction[axis[i]] = axis_steps[i] < 0 ? -1 : 1;

    if (!KINEMATICS_PrepareRampWithBoundaryRates(
            next.interpolation.master_steps, step_rate,
            entry_step_rate, exit_step_rate, acceleration,
            timer_frequency, &next.ramp))
        return false;

    next.step_rate = step_rate;
    next.exit_step_rate = exit_step_rate;
    next.acceleration = acceleration;
    next.timer_frequency = timer_frequency;
    *move = next;
    return true;


}


bool STEPPER_PrepareMove(
    const E_AXIS axis[AXIS_COUNT], const int32_t axis_steps[AXIS_COUNT],
    double step_rate, double acceleration, uint32_t timer_frequency,
    stepper_move_t* move)
{
    return STEPPER_PrepareMoveWithBoundaryRates(
        axis, axis_steps, step_rate, 0.0, 0.0,
        acceleration, timer_frequency, move);
}

bool STEPPER_PrepareSegment(stepper_move_t* move, uint32_t* remaining_delay,
                            step_segment_t* segment)
{
    if (move == NULL || remaining_delay == NULL || segment == NULL ||
        bit_atomic_istrue(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM | EXEC_FEED_HOLD))
        return false;

    stepper_move_t next = *move;

    uint32_t delay = *remaining_delay;
    uint32_t budget = next.timer_frequency / 100U;
    uint32_t minimum_delay = (uint32_t)(
        ((uint64_t)next.timer_frequency * STEPPER_MIN_STEP_LOW_US + 999999ULL) /
        1000000ULL);
    /* A wait or carried remainder shorter than the interrupt takes to run would
     * already have passed when the timer is reloaded. */
    uint32_t event_minimum = (uint32_t)(
        ((uint64_t)next.timer_frequency * STEPPER_MIN_EVENT_US + 999999ULL) /
        1000000ULL);
    if (event_minimum < minimum_delay)
        event_minimum = minimum_delay;

    if (next.timer_frequency != TMR23_FrequencyGet() || budget == 0U ||
        next.interpolation.completed >= next.interpolation.master_steps ||
        (next.ramp.state != ACCEL && next.ramp.state != RUN && next.ramp.state != DECEL) ||
        next.ramp.min_delay <= 0 || next.ramp.step_delay < next.ramp.min_delay ||
        (uint64_t)next.ramp.min_delay * 1000000ULL <
            (uint64_t)next.timer_frequency * STEPPER_MIN_STEP_LOW_US ||
        delay < minimum_delay || delay > (uint32_t)next.ramp.step_delay)
        return false;

    for (unsigned int i = 0U; i < AXIS_COUNT; i++) {
        if (next.direction[i] != 1 && next.direction[i] != -1)
            return false;
    }

    stepper_interpolation_t check = next.interpolation;

    uint8_t axes;

    if (STEPPER_InterpolationNext(&check, &axes) != STEPPER_INTERPOLATION_STEP)
        return false;

    step_segment_t prepared = {0};
    prepared.interpolation = next.interpolation;
    prepared.ramp = next.ramp;

    for (unsigned int i = 0U; i < AXIS_COUNT; i++)
        prepared.direction[i] = next.direction[i];

    prepared.remaining_delay = delay;
    prepared.timer_frequency = next.timer_frequency;

    while (budget > 0U) {
        if (bit_atomic_istrue(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM | EXEC_FEED_HOLD))
            return false;

        if (delay > budget) {
            uint32_t elapsed = budget;
            if (delay - budget < event_minimum && delay >= event_minimum)
                elapsed = delay - event_minimum;

            /* Keep the next step delay intact instead of creating a short tail. */
            if (prepared.total_steps != 0U && elapsed < event_minimum)
                break;
                
            delay -= elapsed;
            prepared.duration_ticks += elapsed;
            break;
        }

        budget -= delay;
        prepared.duration_ticks += delay;

        if (prepared.total_steps >= SEGMENT_STEP_CAPACITY ||
            next.ramp.step_count == UINT32_MAX ||
            STEPPER_InterpolationNext(&next.interpolation, &axes) != STEPPER_INTERPOLATION_STEP)
            return false;
        
        prepared.step_delays[prepared.total_steps] = delay;

        next.ramp.step_count++;
        prepared.total_steps++;

        if (!STEPPER_AdvanceRamp(&next.ramp))
            return false;

        if (next.ramp.state == STOP) {           
            if (next.interpolation.completed != next.interpolation.master_steps &&
                (bit_isfalse(next.flags, STEPPER_HOLD_ACTIVE) ||
                next.ramp.step_count != next.ramp.total_steps))
                return false;
            delay = 0U;
            break;
        }

        if (next.interpolation.completed == next.interpolation.master_steps ||
            next.ramp.step_delay < next.ramp.min_delay)
            return false;

        delay = (uint32_t)next.ramp.step_delay;

        if (prepared.total_steps == SEGMENT_STEP_CAPACITY)
            break;
    }

    if (bit_atomic_istrue(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM | EXEC_FEED_HOLD))
        return false;

    prepared.ends_at_rest = (next.ramp.state == STOP && next.exit_step_rate == 0.0) ? 1U : 0U;
    *move = next;
    *remaining_delay = delay;
    *segment = prepared;
    return true;
}

bool STEPPER_ServiceSegments(segment_buffer_t* buffer, stepper_move_t* move,
                            uint32_t* remaining_delay)
{
    if (buffer == NULL || move == NULL || remaining_delay == NULL)
        return false;

    step_segment_t* segment;
    uint32_t next_index;

    if (!segment_buffer_reserve(buffer, &segment, &next_index))
        return false;

    stepper_move_t next = *move;
    uint32_t delay = *remaining_delay;
    stepper_segment_cursor_t validation;

    if (!STEPPER_PrepareSegment(&next, &delay, segment) ||
        !STEPPER_SegmentBegin(segment, &validation) ||
        bit_atomic_istrue(cnc_runtime.execute,
                        EXEC_RESET | EXEC_ALARM | EXEC_FEED_HOLD))
        return false;

    segment_buffer_publish(buffer, next_index);
    *move = next;
    *remaining_delay = delay;
    return true;
}

bool STEPPER_PrepareHoldThroughBlock(stepper_move_t* move, double entry_step_rate,
                                        double* exit_step_rate)
{
    if (move == NULL || exit_step_rate == NULL ||
        !isfinite(entry_step_rate) || entry_step_rate <= 0.0 ||
        !isfinite(move->step_rate) || entry_step_rate > move->step_rate ||
        move->timer_frequency != TMR23_FrequencyGet() ||
        move->interpolation.completed >= move->interpolation.master_steps ||
        (move->ramp.state != ACCEL && move->ramp.state != RUN &&
        move->ramp.state != DECEL) ||
        move->ramp.step_count >= move->ramp.total_steps ||
        bit_istrue(move->flags, STEPPER_HOLD_ACTIVE))
        return false;

    stepper_interpolation_t check = move->interpolation;
    uint8_t axes;
    if (STEPPER_InterpolationNext(&check, &axes) != STEPPER_INTERPOLATION_STEP)
        return false;

    double virtual_steps;
    if (!KINEMATICS_CalculateVirtualSteps(entry_step_rate, move->acceleration,
                                        &virtual_steps))
        return false;
    double stop_steps = ceil(virtual_steps);
    uint32_t remaining_steps = move->interpolation.master_steps -
                                move->interpolation.completed;
    if (!isfinite(stop_steps) || stop_steps < 1.0)
        return false;

    double exit_rate = 0.0;
    if (stop_steps > (double)remaining_steps) {
        stop_steps = (double)remaining_steps;
        exit_rate = sqrt(2.0 * move->acceleration *
                        (virtual_steps - stop_steps));
        if (!isfinite(exit_rate) || exit_rate <= 0.0 ||
            exit_rate > entry_step_rate)
            return false;
    }

    stepper_ramp_t ramp;
    if (!KINEMATICS_PrepareRampWithBoundaryRates(
            (uint32_t)stop_steps, entry_step_rate, entry_step_rate, exit_rate,
            move->acceleration, move->timer_frequency, &ramp))
        return false;

    move->ramp = ramp;
    move->exit_step_rate = exit_rate;
    bit_true(move->flags, STEPPER_HOLD_ACTIVE);
    *exit_step_rate = exit_rate;
    return true;
}

bool STEPPER_PrepareHold(stepper_move_t* move, double entry_step_rate)
{
    if (move == NULL)
        return false;

    stepper_move_t next = *move;
    double exit_rate;
    if (!STEPPER_PrepareHoldThroughBlock(&next, entry_step_rate, &exit_rate) ||
        exit_rate != 0.0)
        return false;

    *move = next;
    return true;
}

bool STEPPER_PrepareHoldPath(stepper_move_t* blocks, const double* scales,
                            const double* entry_limits, size_t count,
                            double entry_step_rate, size_t* blocks_used)
{
    if (blocks == NULL || scales == NULL || entry_limits == NULL ||
        blocks_used == NULL || count == 0U)
        return false;

    size_t stop_index = count;
    for (unsigned int pass = 0U; pass < 2U; pass++) {
        double rate = entry_step_rate;
        for (size_t i = 0U; i < count; i++) {
            if (!isfinite(scales[i]) || scales[i] <= 0.0)
                return false;

            stepper_move_t candidate = blocks[i];
            double exit_rate;
            if (!STEPPER_PrepareHoldThroughBlock(&candidate, rate, &exit_rate))
                return false;
            if (pass != 0U)
                blocks[i] = candidate;

            if (exit_rate == 0.0) {
                if (pass == 0U)
                    stop_index = i;
                else {
                    if (i != stop_index)
                        return false;
                    *blocks_used = i + 1U;
                    return true;
                }
                break;
            }

            if (i + 1U == count || !isfinite(scales[i + 1U]) ||
                scales[i + 1U] <= 0.0 || !isfinite(entry_limits[i + 1U]) ||
                entry_limits[i + 1U] < 0.0)
                return false;

            double path_speed = exit_rate / scales[i];
            rate = path_speed * scales[i + 1U];
            if (!isfinite(path_speed) || path_speed <= 0.0 ||
                path_speed > entry_limits[i + 1U] ||
                !isfinite(rate) || rate <= 0.0)
                return false;
        }
        if (stop_index == count)
            return false;
    }
    return false;
}

bool STEPPER_PrepareResume(stepper_move_t* move)
{
    if (move == NULL || cnc_runtime.state != STATE_HOLD ||
        TMR23_IsRunning() || TMR4_IsRunning() ||
        bit_atomic_isfalse(move->flags, STEPPER_HOLD_ACTIVE) ||
        bit_istrue(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM | EXEC_FEED_HOLD) ||
        move->interpolation.completed >= move->interpolation.master_steps ||
        move->timer_frequency != TMR23_FrequencyGet())
        return false;

    stepper_ramp_t next;
    if (!KINEMATICS_PrepareRamp(move->interpolation.master_steps -
                                move->interpolation.completed,
                                move->step_rate, move->acceleration,
                                move->timer_frequency, &next))
        return false;

    uint32_t interrupt_state = __builtin_disable_interrupts();
    bool handled = cnc_runtime.state == STATE_HOLD &&
        !TMR23_IsRunning() && !TMR4_IsRunning() &&
        bit_atomic_istrue(move->flags, STEPPER_HOLD_ACTIVE) &&
        bit_isfalse(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM | EXEC_FEED_HOLD);
    if (handled)
        move->ramp = next;
    __builtin_mtc0(12, 0, interrupt_state);

    return handled;
}

bool STEPPER_StartMove(void)
{
    if (TMR23_IsRunning() || TMR4_IsRunning())
        return false;

    if (cnc_runtime.state != STATE_CYCLE && cnc_runtime.state != STATE_JOG && cnc_runtime.state != STATE_HOMING)
        return false;

    if (bit_istrue(cnc_runtime.settings_flags, SETTINGS_TIMER_FAULT) || cnc_runtime.pulse_period == 0U)
        return false;

    if (bit_istrue(cnc_runtime.execute, EXEC_ALARM) || bit_istrue(cnc_runtime.execute, EXEC_RESET))
        return false;

    if (stepper_move.interpolation.completed >= stepper_move.interpolation.master_steps)
        return false;

    if (stepper_move.ramp.state != ACCEL && stepper_move.ramp.state != RUN && stepper_move.ramp.state != DECEL)
        return false;

    if (stepper_move.ramp.step_delay < 2)
        return false;

    uint32_t timer23_frequency = TMR23_FrequencyGet();
    uint32_t timer4_frequency = TMR4_FrequencyGet();

    if (timer23_frequency == 0U || timer4_frequency == 0U)
        return false;

    if ((uint64_t)stepper_move.ramp.step_delay * 1000000ULL <
        (uint64_t)timer23_frequency * STEPPER_MIN_STEP_LOW_US)
        return false;

    uint64_t minimum_interval =
        (((uint64_t)cnc_runtime.pulse_period + 1U) * timer23_frequency
        + timer4_frequency - 1U) / timer4_frequency
        + ((uint64_t)STEPPER_MIN_STEP_LOW_US * timer23_frequency
        + 999999ULL) / 1000000ULL;

    if (stepper_move.ramp.min_delay < 1 ||
        (uint64_t)stepper_move.ramp.min_delay < minimum_interval)
        return false;

    if (!STEPPER_SetDirections(&stepper_move,
                                SETTINGS_GetCurrent()->step_direction_invert))
        return false;

    StepX_Clear();
    StepY_Clear();
    StepZ_Clear();
    #if defined(_A_PIN)
    StepA_Clear();
    #endif

    cnc_runtime.step_low_started = CORETIMER_CounterGet();

    TMR4_PeriodSet(cnc_runtime.pulse_period);
    if (!TMR23_PeriodSet((uint32_t)stepper_move.ramp.step_delay - 1U))
        return false;

    return false;  // Temporary: startup isn't complete yet
}

void STEPPER_StopMove(void)
{
    TMR23_Stop();
    if (!TMR4_IsRunning())
        bit_atomic_false(segment_buffer.flags, STEPPER_BUFFER_ACTIVE |
                                              STEPPER_BUFFER_DIRECTION_PENDING);
}


bool  STEPPER_AdvanceRamp(stepper_ramp_t* ramp)
{
    if (ramp == NULL)
        return false;

    stepper_ramp_t next = *ramp;
    if (next.mode == STEPPER_RAMP_BOUNDARY_ACCEL ||
        next.mode == STEPPER_RAMP_BOUNDARY_DECEL) {
        if (next.state == STOP)
            return true;
    
        if ((next.state != ACCEL && next.state != RUN &&
             !(next.mode == STEPPER_RAMP_BOUNDARY_DECEL && next.state == DECEL)) ||
            next.total_steps == 0U ||
            next.step_count == 0U || next.step_count > next.total_steps ||
            next.min_delay <= 0 || next.step_delay < next.min_delay)
            return false;
    
        if (next.step_count == next.total_steps) {
            next.state = STOP;
            *ramp = next;
            return true;
        }

        if (next.mode == STEPPER_RAMP_BOUNDARY_DECEL &&
            next.step_count >= next.decel_start) {
            uint32_t ending_start = next.total_steps > STEPPER_RAMP_STARTUP_STEPS ?
                                    next.total_steps - STEPPER_RAMP_STARTUP_STEPS : 0U;
            if (next.decel_start > next.total_steps ||
                next.decel_full_start < next.decel_start ||
                next.decel_full_start > next.total_steps ||
                next.decel_full_start - next.decel_start > 1U ||
                next.decel_ending_start != ending_start)
                return false;
            next.state = DECEL;
            uint64_t interval;
            if (next.step_count >= next.decel_ending_start) {
                interval = next.decel_ending_intervals_q8[
                    next.step_count - next.decel_ending_start];
            } else if (next.step_count < next.decel_full_start) {
                interval = next.decel_transition_interval_q8;
            } else if (next.step_count - next.decel_full_start <
                       STEPPER_RAMP_STARTUP_STEPS) {
                interval = next.decel_startup_intervals_q8[
                    next.step_count - next.decel_full_start];
                next.remainder_q8 = 0U;
            } else {
                if (next.interval_q8 == 0U ||
                    next.interval_q8 > (uint64_t)INT32_MAX * STEPPER_RAMP_Q8_SCALE)
                    return false;
                uint64_t remaining = (uint64_t)(next.total_steps - next.step_count) *
                                     STEPPER_RAMP_Q8_SCALE;
                uint64_t index_limit = ((uint64_t)INT32_MAX - 1U) *
                                       STEPPER_RAMP_Q8_SCALE;
                if (remaining > index_limit ||
                    next.decel_virtual_end_q8 > index_limit - remaining)
                    return false;
                uint64_t index = next.decel_virtual_end_q8 + remaining;
                /* Reverse the AVR446 acceleration recurrence for deceleration. */
                uint64_t denominator = 4U * index - STEPPER_RAMP_Q8_SCALE;
                if (next.remainder_q8 >= 4U * index_limit)
                    return false;
                uint64_t numerator = 2U * next.interval_q8 * STEPPER_RAMP_Q8_SCALE +
                                     next.remainder_q8;
                uint64_t increment = numerator / denominator;
                if (increment > (uint64_t)INT32_MAX * STEPPER_RAMP_Q8_SCALE -
                                next.interval_q8)
                    return false;
                interval = next.interval_q8 + increment;
                next.remainder_q8 = numerator % denominator;
            }
            if (interval == 0U ||
                interval > (uint64_t)INT32_MAX * STEPPER_RAMP_Q8_SCALE)
                return false;
            next.interval_q8 = interval;
            uint64_t ticks = (interval + STEPPER_RAMP_Q8_SCALE / 2U) /
                             STEPPER_RAMP_Q8_SCALE;
            if (ticks < (uint64_t)next.min_delay)
                ticks = (uint64_t)next.min_delay;
            next.step_delay = (int32_t)ticks;
            *ramp = next;
            return true;
        }

        if (next.state == RUN || next.step_count >= next.cruise_start) {
            next.state = RUN;
            next.step_delay = next.min_delay;
            *ramp = next;
            return true;
        }
        
        if (next.virtual_index_q8 > ((uint64_t)INT32_MAX - 1U) * STEPPER_RAMP_Q8_SCALE)
            return false;
        
        next.virtual_index_q8 += STEPPER_RAMP_Q8_SCALE;
        
        uint64_t interval;
        
        if (next.step_count < STEPPER_RAMP_STARTUP_STEPS) {
            interval = next.startup_intervals_q8[next.step_count];
        } else if (next.step_count == next.transition_step) {
            interval = next.transition_interval_q8;
        } else {
            if (next.interval_q8 == 0U ||
                next.interval_q8 > (uint64_t)INT32_MAX * STEPPER_RAMP_Q8_SCALE)
                return false;
        
            uint64_t denominator = 4U * next.virtual_index_q8 +
                                STEPPER_RAMP_Q8_SCALE;
            if (next.remainder_q8 >= denominator)
                return false;
        
            uint64_t numerator = 2U * next.interval_q8 * STEPPER_RAMP_Q8_SCALE +
                                next.remainder_q8;
            uint64_t decrement = numerator / denominator;
        
            if (decrement >= next.interval_q8)
                return false;
        
            interval = next.interval_q8 - decrement;
            next.remainder_q8 = numerator % denominator;
        }
        
        if (interval == 0U ||
            interval > (uint64_t)INT32_MAX * STEPPER_RAMP_Q8_SCALE)
            return false;
        
        next.interval_q8 = interval;
        
        uint64_t ticks = (interval + STEPPER_RAMP_Q8_SCALE / 2U) /
                        STEPPER_RAMP_Q8_SCALE;
        if (ticks < (uint64_t)next.min_delay)
            ticks = (uint64_t)next.min_delay;
        
        next.step_delay = (int32_t)ticks;
        *ramp = next;
        return true;
    }
    
    if (next.mode != STEPPER_RAMP_LEGACY)
        return false;

    switch (next.state) {
        case STOP:
            break;
        case  ACCEL:
            if (next.min_delay <= 0 || !STEPPER_CalculateDelay(&next))
                return false;
            if (next.step_delay <= next.min_delay)
                next.step_delay = next.min_delay;
            if (next.step_count > next.max_step_limit)
                next.state =  RUN;
            if (next.step_count >= next.decel_start) {
                next.accel_count = next.decel_val;
                next.remainder = 0;
                next.state =  DECEL;
            }
            break;
        case  RUN:
                if (next.min_delay <= 0)
                    return false;
            
                next.step_delay = next.min_delay;
            
                if (next.decel_start == next.total_steps && next.decel_val == 0) {
                    if (next.total_steps == 0U || next.step_count > next.total_steps)
                        return false;
            
                    if (next.step_count == next.total_steps)
                        next.state = STOP;

                } else if (next.step_count >= next.decel_start) {
                    next.accel_count = next.decel_val;
                    next.remainder = 0;
                    next.state = DECEL;
                }
                break;
            case DECEL:
                if (next.accel_count >= -1) {
                    next.state = STOP;
                    break;
                }

                if (!STEPPER_CalculateDelay(&next))
                    return false;
                break;
        default:
            return false;
    }

    *ramp = next;
    return true;
}



stepper_interpolation_result_t  STEPPER_InterpolationNext( stepper_interpolation_t* interpolation, uint8_t* axes)
{
    if (interpolation == NULL || axes == NULL ||
        (uint16_t)interpolation->master_axis >= AXIS_COUNT ||
        interpolation->master_steps == 0U ||
        interpolation->completed > interpolation->master_steps)
        return STEPPER_INTERPOLATION_ERROR;

    for (uint16_t i = 0; i < AXIS_COUNT - 1U; i++) {
        if ((uint16_t)interpolation->follower_axis[i] >= AXIS_COUNT ||
            interpolation->master_axis == interpolation->follower_axis[i] ||
            interpolation->follower_steps[i] > interpolation->master_steps ||
            interpolation->error[i] < -2 * (int64_t)interpolation->master_steps ||
            interpolation->error[i] >= 2 * (int64_t)interpolation->master_steps)
            return STEPPER_INTERPOLATION_ERROR;

        for (uint16_t j = 0; j < i; j++) {
            if (interpolation->follower_axis[i] == interpolation->follower_axis[j])
                return STEPPER_INTERPOLATION_ERROR;
        }
    }

    if (interpolation->completed == interpolation->master_steps)
        return STEPPER_INTERPOLATION_COMPLETE;

    uint8_t next_axes = (uint8_t)bit(interpolation->master_axis);
    for (uint16_t i = 0; i < AXIS_COUNT - 1U; i++) {
        if (interpolation->error[i] < 0) {
            interpolation->error[i] += 2 * (int64_t)interpolation->follower_steps[i];
        } else {
            bit_true(next_axes, bit(interpolation->follower_axis[i]));
            interpolation->error[i] += 2 * ((int64_t)interpolation->follower_steps[i] -
                                            interpolation->master_steps);
        }
    }
    interpolation->completed++;
    *axes = next_axes;
    return STEPPER_INTERPOLATION_STEP;
}


static bool STEPPER_CalculateDelay(stepper_ramp_t* ramp)
{
    if (ramp->accel_count == INT32_MAX || ramp->step_delay <= 0)
        return false;

    int32_t count = ramp->accel_count + 1;
    int64_t numerator = (int64_t)ramp->step_delay * 2 + ramp->remainder;
    int64_t denominator = (int64_t)count * 4 + 1;
    int64_t delay = (int64_t)ramp->step_delay - numerator / denominator;
    int64_t remainder = numerator % denominator;

    if (delay <= 0 || delay > INT32_MAX ||
        remainder < INT32_MIN || remainder > INT32_MAX)
        return false;

    ramp->accel_count = count;
    ramp->step_delay = (int32_t)delay;
    ramp->remainder = (int32_t)remainder;
    return true;
}


static bool STEPPER_SetDirectionValues(const int8_t direction[AXIS_COUNT],
                                       uint8_t step_direction_invert)
{
    if (direction == NULL)
        return false;

    uint8_t axes = 0U;

    for (uint16_t i = 0U; i < AXIS_COUNT; i++) {
        if (direction[i] != 1 && direction[i] != -1)
            return false;

        if (direction[i] < 0)
            bit_true(axes, bit(i));
    }

    bit_toggle(axes, step_direction_invert);

    if (bit_istrue(axes, bit(AXIS_X))) DirX_Set();
    else DirX_Clear();

    if (bit_istrue(axes, bit(AXIS_Y))) DirY_Set();
    else DirY_Clear();

    if (bit_istrue(axes, bit(AXIS_Z))) DirZ_Set();
    else DirZ_Clear();

    #if defined(_A_PIN)
    if (bit_istrue(axes, bit(AXIS_A))) DirA_Set();
    else DirA_Clear();
    #endif

    return true;
}

bool STEPPER_SetDirections(const stepper_move_t* move, uint8_t step_direction_invert)
{
    if (move == NULL)
        return false;
    return STEPPER_SetDirectionValues(move->direction, step_direction_invert);
}



