#ifndef STEPPER_H
#define STEPPER_H

#include "globals.h"

#define SEGMENT_BUFFER_SIZE 6U
#define SEGMENT_STEP_CAPACITY 1024U

#define STEPPER_RAMP_Q8_SCALE 256U
#define STEPPER_RAMP_STARTUP_STEPS 4U

typedef enum {
    STOP,
    ACCEL,
    RUN,
    DECEL
} stepper_ramp_state_t;


typedef enum {
    STEPPER_RAMP_LEGACY = 0,
    STEPPER_RAMP_BOUNDARY_ACCEL,
    STEPPER_RAMP_BOUNDARY_DECEL
} stepper_ramp_mode_t;
typedef struct {
    stepper_ramp_state_t state;
    int32_t step_delay;
    int32_t min_delay;
    int32_t accel_count;
    int32_t decel_val;
    int32_t remainder;
    uint32_t step_count;
    uint32_t max_step_limit;
    uint32_t decel_start;
    uint32_t total_steps;
    stepper_ramp_mode_t mode;
    uint64_t interval_q8;
    uint64_t virtual_index_q8;
    uint64_t remainder_q8;
    uint64_t startup_intervals_q8[STEPPER_RAMP_STARTUP_STEPS];
    uint32_t cruise_start;
    uint32_t transition_step;
    uint64_t transition_interval_q8;
    uint32_t decel_full_start;
    uint32_t decel_ending_start;
    uint64_t decel_virtual_end_q8;
    uint64_t decel_transition_interval_q8;
    uint64_t decel_startup_intervals_q8[STEPPER_RAMP_STARTUP_STEPS];
    uint64_t decel_ending_intervals_q8[STEPPER_RAMP_STARTUP_STEPS];
} stepper_ramp_t;

typedef struct {
    E_AXIS master_axis;
    E_AXIS follower_axis[AXIS_COUNT -1];
    uint32_t master_steps;
    uint32_t follower_steps[AXIS_COUNT - 1];
    uint32_t completed;
    int64_t error[AXIS_COUNT - 1];
} stepper_interpolation_t;

/* Start-of-segment snapshots; this buffer is not connected to motion yet. */
typedef struct {
    stepper_interpolation_t interpolation;
    stepper_ramp_t ramp;
    int8_t direction[AXIS_COUNT];
    uint32_t total_steps;      /* Master steps; zero permits a wait-only segment. */
    uint32_t duration_ticks;   /* Duration in Timer2/3 ticks. */
    uint32_t remaining_delay;  /* Ticks until the next master step. */
    uint32_t timer_frequency;
    uint8_t ends_at_rest;      /* Last segment of a ramp that stops at zero rate. */
    uint32_t step_delays[SEGMENT_STEP_CAPACITY];
} step_segment_t;

typedef struct {
    const step_segment_t* segment;
    stepper_interpolation_t interpolation;
    uint32_t step_index;
    uint32_t elapsed_ticks;
} stepper_segment_cursor_t;

typedef enum {
    STEPPER_SEGMENT_ERROR,
    STEPPER_SEGMENT_STEP,
    STEPPER_SEGMENT_WAIT,
    STEPPER_SEGMENT_COMPLETE
} stepper_segment_result_t;

typedef struct {
    stepper_segment_cursor_t confirmed;
    stepper_segment_cursor_t scheduled;
    stepper_segment_result_t pending;
} stepper_segment_execution_t;

typedef struct segment_buffer {
    step_segment_t blocks[SEGMENT_BUFFER_SIZE];
    uint32_t read_index;
    uint32_t write_index;
    stepper_segment_execution_t execution;
    uint32_t flags;
    uint32_t completed_blocks; /* Transitions; the last pulse may still be high. */
    uint8_t scheduled_axes;
    uint8_t direction_invert;
    int8_t pending_direction[AXIS_COUNT];
} segment_buffer_t;

typedef enum {
    STEPPER_QUEUE_ERROR,
    STEPPER_QUEUE_EMPTY,
    STEPPER_QUEUE_READY
} stepper_queue_result_t;

typedef struct stepper_move {
    stepper_interpolation_t interpolation;
    stepper_ramp_t ramp;
    int8_t direction[AXIS_COUNT];
    volatile uint32_t flags;
    double step_rate;
    double exit_step_rate;
    double acceleration;
    uint32_t timer_frequency;
} stepper_move_t ;

typedef enum {
    STEPPER_INTERPOLATION_ERROR,
    STEPPER_INTERPOLATION_COMPLETE,
    STEPPER_INTERPOLATION_STEP
} stepper_interpolation_result_t;

bool  STEPPER_AdvanceRamp(stepper_ramp_t* ramp);

/** This queue has exactly one producer and one consumer.
 * Initialize it only while both are stopped.
 */
bool segment_buffer_init(segment_buffer_t* buffer);

/** Validate and enqueue a prepared segment of at most 10 ms at the Timer2/3
 * frequency; five segments fit in the buffer. This is a foreground operation.
 */
bool segment_buffer_enqueue(segment_buffer_t* buffer, const step_segment_t* segment);

/** Read the oldest segment. The pointer remains valid until it is dequeued or
 * the buffer is reinitialized. The consumer must not modify the segment.
 */
bool segment_buffer_peek(const segment_buffer_t* buffer, const step_segment_t** segment);

/** Release the oldest segment after the consumer has finished using it. */
bool segment_buffer_dequeue(segment_buffer_t* buffer);

/** Read the segment count; on failure count is unchanged. Concurrent updates
 * may change the result immediately.
 */
bool segment_buffer_count(const segment_buffer_t* buffer, uint8_t* count);

/** Validate a segment in the foreground and initialize a replay cursor.
 * The segment must remain immutable and queued until replay is complete.
 * This function can inspect every step and must not run in a timer ISR.
 */
bool STEPPER_SegmentBegin(const step_segment_t* segment,
                          stepper_segment_cursor_t* cursor);

/** Initialize a cursor from the validated queue head in constant time.
 * The consumer must retain the queue head until the cursor is finished, then
 * dequeue it. EMPTY must be treated as an underrun if more motion is required.
 */
stepper_queue_result_t STEPPER_QueueSegmentBegin(
    const segment_buffer_t* buffer, stepper_segment_cursor_t* cursor);

/** Return the next scheduled step or trailing wait in timer ticks.
 * STEP and WAIT advance the cursor; COMPLETE and ERROR leave outputs unchanged.
 * A returned step is scheduled, not confirmation of a physical pulse.
 * This interface does not handle realtime events, timers, or motor outputs.
 */
stepper_segment_result_t STEPPER_SegmentNext(stepper_segment_cursor_t* cursor,
                                            uint32_t* ticks, uint8_t* axes);

/** Begin execution tracking for the queue head. The consumer must retain the
 * segment until all scheduled events have actually occurred and been confirmed.
 * The caller must not reinitialize or dequeue the segment while it is in use.
 * Start a new execution only when no earlier event is pending.
 */
stepper_queue_result_t STEPPER_ExecutionBegin(
    const segment_buffer_t* buffer, stepper_segment_execution_t* execution);

/** Schedule one event without advancing the confirmed cursor. Another event
 * cannot be scheduled until the pending event is confirmed.
 */
stepper_segment_result_t STEPPER_ExecutionSchedule(
    stepper_segment_execution_t* execution, uint32_t* ticks, uint8_t* axes);

/** Confirm the pending event only after the step pulse has been asserted, or
 * after the complete wait has elapsed. This does not read hardware or provide
 * synchronization with interrupts, queue reset, or feed-hold planning. A live
 * caller must synchronize pulse assertion, confirmation, and snapshot reads.
 */
bool STEPPER_ExecutionConfirm(stepper_segment_execution_t* execution,
                            stepper_segment_result_t event);

/** Prime the buffered timer consumer without starting either timer.
 * The queue and consumer must be stopped. The caller must validate adjacent
 * planner blocks and their junction speeds.
 * A queue underrun stops the timer and raises an alarm.
 */
bool STEPPER_BufferedBegin(uint32_t* ticks);

/** Shortest allowed step interval in Timer2/3 ticks: the Timer4 pulse plus the
 * minimum STEP-low time. Returns 0 when the timers or pulse width are invalid.
 */
uint32_t STEPPER_MinimumStepInterval(void);

/** Prime the consumer from the queue head, apply its directions and pulse
 * width, and start Timer2/3. Returns false, with the timers stopped, if any
 * precondition fails. The consumer stops itself after a segment that ends at
 * rest when nothing else is queued.
 */
bool STEPPER_BufferedStart(void);

/** True when the consumer and both timers are stopped. */
bool STEPPER_BufferedIdle(void);

/** Number of planner blocks fully stepped since the queue was initialized. */
uint32_t STEPPER_BufferedCompleted(void);


/** register the callbacks and any other declerations */
void STEPPER_Initialize(void);

/** Prepare four-axis Bresenham interpolation. */
bool STEPPER_InterpolationInitialize(stepper_interpolation_t* interpolation, const E_AXIS axis[AXIS_COUNT],const uint32_t steps[AXIS_COUNT]);

/** Return the axes to pulse for the next master step. */
stepper_interpolation_result_t STEPPER_InterpolationNext(stepper_interpolation_t* interpolation, uint8_t* axes);

/** Prepare a stepper move with the specified axis steps, step rate, acceleration, and timer frequency. */
bool STEPPER_PrepareMove(const E_AXIS axis[AXIS_COUNT], const int32_t axis_steps[AXIS_COUNT], double step_rate, double acceleration, uint32_t timer_frequency, stepper_move_t* move);

bool STEPPER_PrepareMoveWithBoundaryRates(
    const E_AXIS axis[AXIS_COUNT],
    const int32_t axis_steps[AXIS_COUNT],
    double step_rate, double entry_step_rate, double exit_step_rate,
    double acceleration, uint32_t timer_frequency, stepper_move_t* move);

/** Prepare a segment from a producer-owned move without starting motion.
 * @param move is the prepared stepper move.
 * @param remaining_delay is the time to the next master step in Timer2/3 ticks.
 * @param segment is the output segment to be enqueued.
 * @returns false if preparation fails, true otherwise.
 */
bool STEPPER_PrepareSegment(stepper_move_t* move, uint32_t* remaining_delay,
                            step_segment_t* segment);

/** Service and enqueue prepared segments from the producer-owned move.
 * @param buffer is the segment buffer to enqueue into.
 * @param move is the prepared stepper move.
 * @param remaining_delay is the time to the next master step in Timer2/3 ticks.
 * @returns false if no segments were enqueued, true otherwise.
 */
bool STEPPER_ServiceSegments(segment_buffer_t* buffer, stepper_move_t* move,
                        uint32_t* remaining_delay);

/** Prepare a controlled stop within the remaining interpolation path.
 * The caller must supply the actual boundary rate and an unpublished snapshot
 * synchronized with execution. This does not cancel queued motion, handle
 * realtime events, cross planner blocks, or start the timers.
 * On failure the move is unchanged.
 */
bool STEPPER_PrepareHold(stepper_move_t* move, double entry_step_rate);

/** Prepare braking through the remainder of one block.
 * The returned exit rate is in this block's master steps per second; a nonzero
 * rate requires a following block and conversion through path units. The caller
 * must validate junction limits and prepare the entire stop before execution.
 * This does not synchronize with execution or cancel queued segments.
 * The exit-rate output must not overlap the move. On failure, both are unchanged.
 */
bool STEPPER_PrepareHoldThroughBlock(stepper_move_t* move, double entry_step_rate,
                                     double* exit_step_rate);

/** Prepare a complete stop across consecutive motion blocks.
 * scales are master steps per path unit; entry_limits are junction speeds in
 * path units per second. Index zero is the already-established entry.
 * The arrays and blocks_used must not overlap or be modified concurrently.
 * On failure blocks and blocks_used are unchanged. The caller must supply a
 * synchronized execution boundary and manage planner ownership and queued
 * segments separately.
 */
bool STEPPER_PrepareHoldPath(stepper_move_t* blocks, const double* scales,
                            const double* entry_limits, size_t count,
                            double entry_step_rate, size_t* blocks_used);

/** Rebuild the remaining ramp from rest without starting motion or clearing
 * the hold flag. Returns false without changing the move if preparation fails.
 * @param move is the prepared stepper move to resume.
 * @returns false if preparation fails, true otherwise.
 */
bool STEPPER_PrepareResume(stepper_move_t* move);

/** Set the stepper motor directions based on the specified move and step direction invert mask.
 * @param move is the prepared stepper move.
 * @param step_direction_invert is the mask for inverting step directions.
 * @returns failure, directions are unchanged.
 */
bool STEPPER_SetDirections(const stepper_move_t* move, uint8_t step_direction_invert);

/** Start the prepared stepper move. Returns true if the move was successfully started. */
bool STEPPER_StartMove(void);

/** Stop new steps; Timer4 finishes any active pulse. */
void STEPPER_StopMove(void);


#endif // STEPPER_H