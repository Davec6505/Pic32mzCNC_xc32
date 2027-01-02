#include "globals.h"
#include "gcode/gcode_parser.h"
#include "motion/planner.h"
#include "motion/stepper.h"
#include "motion/arc.h"
#include "coretimer.h"
#include "tmr23.h"

#include <math.h>

/* Start a cycle once this many blocks are queued, or after the queue has been
 * quiet for the settle time, so look-ahead can blend the opening blocks. */
#define MOTION_START_BLOCKS     8U
#define MOTION_START_SETTLE_US  20000U
#define MOTION_PRIME_SEGMENTS   3U
#define MOTION_HOLD_BLOCKS      48U     /* Enough for braking across a finely segmented arc. */
#define MOTION_ARC_BATCH        1U      /* Each queued block re-plans the whole look-ahead in software
                                         * double math (about 1 ms); more per call starves the step queue. */
#define MOTION_DEFAULT_PULLOFF  1.0f    /* Used when $27 is not positive. */
#define MOTION_MM_PER_INCH      25.4f
#define MOTION_ALL_AXES         (bit(AXIS_X) | bit(AXIS_Y) | bit(AXIS_Z) | bit(AXIS_A))

typedef enum {
    MOTION_HOLD_NONE = 0,
    MOTION_HOLD_PAUSE,              /* Nothing was stepping; paused in place. */
    MOTION_HOLD_BRAKE               /* Decelerating, or stopped after braking. */
} motion_hold_t;

typedef enum {
    HOMING_SEEK = 0,                /* Fast approach until the switch trips. */
    HOMING_PULLOFF_1,
    HOMING_LOCATE,                  /* Slow re-approach for an accurate trip point. */
    HOMING_PULLOFF_2,
    HOMING_WAIT_AFTER_SEEK,
    HOMING_WAIT_AFTER_PULLOFF_1,
    HOMING_WAIT_AFTER_LOCATE,
    HOMING_WAIT_AFTER_PULLOFF_2
} homing_phase_t;

typedef struct {
    uint8_t remaining;              /* Axes still to be homed. */
    E_AXIS axis;
    homing_phase_t phase;
    bool active;
    bool moving;                    /* The current phase has been started. */
    bool stopping;                  /* Waiting for the steppers after a trip. */
    uint32_t wait_last;
    uint64_t wait_remaining;
} motion_homing_t;

typedef struct {
    arc_t geometry;
    gcode_motion_block block;       /* The undecided G2/G3 block. */
    uint32_t index;                 /* Segments queued so far. */
    bool active;
} motion_arc_t;

typedef struct {
    motion_plan_segment_t plan;     /* Copy of the block being produced. */
    stepper_move_t producer;
    stepper_move_t hold_moves[MOTION_HOLD_BLOCKS];
    stepper_move_t resume;          /* Remainder of a block stopped mid-way. */
    motion_homing_t homing;
    motion_arc_t arc;
    uint32_t remaining_delay;
    uint32_t inflight;              /* Claimed motion blocks not yet released. */
    uint32_t reaped;                /* Completions already released. */
    uint32_t last_count;
    uint32_t last_change;
    uint32_t dwell_last;
    uint64_t dwell_remaining;
    size_t hold_count;
    size_t hold_next;               /* Next braking block still to be claimed. */
    motion_hold_t hold;
    bool resume_valid;
    bool producing;
    bool dwelling;
    bool jog;                       /* The running blocks are a jog. */
    bool jog_cancel;                /* Stopping a jog; the rest is discarded. */
} motion_executor_t;

static motion_executor_t motion;

static void motion_reset(void)
{
    memset(&motion, 0, sizeof(motion));
    (void)segment_buffer_init(&segment_buffer);
}

static CNC_State motion_run_state(void)
{
    if (motion.homing.active)
        return STATE_HOMING;
    return motion.jog ? STATE_JOG : STATE_CYCLE;
}

void GCODE_StopMotion(void)
{
    STEPPER_StopMove();
    motion_reset();
}

/* Release planner blocks the consumer has completely stepped. */
static bool motion_reap(void)
{
    uint32_t completed = STEPPER_BufferedCompleted();
    while (motion.reaped != completed) {
        motion_plan_segment_t released;
        if (motion.inflight == 0U || !planner_buffer_dequeue(&released))
            return false;
        motion.inflight--;
        motion.reaped++;
    }
    return true;
}

static bool motion_start_gate(uint8_t queued)
{
    uint32_t now = CORETIMER_CounterGet();

    if (queued != motion.last_count) {
        motion.last_count = queued;
        motion.last_change = now;
    }
    return queued >= MOTION_START_BLOCKS ||
           (uint32_t)(now - motion.last_change) >=
               (CORE_TIMER_FREQUENCY / 1000000U) * MOTION_START_SETTLE_US;
}

/* Boundary rates come from look-ahead in path units and can exceed the nominal
 * rate by rounding alone; the ramp code requires them not to. */
static double motion_limit_rate(double rate, double nominal)
{
    return rate > nominal ? nominal : rate;
}

static bool motion_prepare(const motion_plan_t* cruise)
{
    static const E_AXIS axis[AXIS_COUNT] = {AXIS_X, AXIS_Y, AXIS_Z, AXIS_A};
    uint32_t minimum = STEPPER_MinimumStepInterval();

    if (minimum == 0U ||
        !STEPPER_PrepareMoveWithBoundaryRates(
            axis, cruise->axis_steps, cruise->nominal_step_rate,
            motion_limit_rate(cruise->entry_step_rate, cruise->nominal_step_rate),
            motion_limit_rate(cruise->exit_step_rate, cruise->nominal_step_rate),
            (double)cruise->max_acceleration_steps_per_s2,
            TMR23_FrequencyGet(), &motion.producer) ||
        motion.producer.ramp.min_delay < 1 ||
        (uint32_t)motion.producer.ramp.min_delay < minimum ||
        motion.producer.ramp.step_delay < motion.producer.ramp.min_delay)
        return false;

    motion.remaining_delay = (uint32_t)motion.producer.ramp.step_delay;
    motion.producing = true;
    return true;
}

/* Measurements for the diagnostic report: how long the foreground takes per
 * pass and per segment while the step timer is running. */
static struct {
    uint32_t last_call;
    uint32_t loop_max;
    uint32_t produce_max;
    uint32_t queue_min;
} motion_stats = {0U, 0U, 0U, UINT32_MAX};

void GCODE_MotionStats(uint32_t* loop_us, uint32_t* produce_us, uint32_t* queue_min)
{
    const uint32_t per_us = CORE_TIMER_FREQUENCY / 1000000U;
    *loop_us = motion_stats.loop_max / per_us;
    *produce_us = motion_stats.produce_max / per_us;
    *queue_min = motion_stats.queue_min;
}

static void motion_stats_pass(void)
{
    uint32_t now = CORETIMER_CounterGet();
    uint8_t queued;

    if (!STEPPER_BufferedIdle()) {
        if (motion_stats.last_call != 0U && now - motion_stats.last_call > motion_stats.loop_max)
            motion_stats.loop_max = now - motion_stats.last_call;
        if (segment_buffer_count(&segment_buffer, &queued) && queued < motion_stats.queue_min)
            motion_stats.queue_min = queued;
    }
    motion_stats.last_call = now;
}

/* Add one segment per call so UART service keeps running between segments. */
static bool motion_produce(void)
{
    uint8_t queued;

    if (!segment_buffer_count(&segment_buffer, &queued))
        return false;
    if (queued >= SEGMENT_BUFFER_SIZE - 1U)
        return true;

    uint32_t started = CORETIMER_CounterGet();
    bool produced = STEPPER_ServiceSegments(&segment_buffer, &motion.producer,
                                           &motion.remaining_delay);
    uint32_t took = CORETIMER_CounterGet() - started;
    if (produced && !STEPPER_BufferedIdle() && took > motion_stats.produce_max)
        motion_stats.produce_max = took;
    if (!produced)
        return bit_atomic_istrue(cnc_runtime.execute,
                                EXEC_RESET | EXEC_ALARM | EXEC_FEED_HOLD);

    if (motion.remaining_delay == 0U)
        motion.producing = false;
    return true;
}

static bool motion_release_head(void)
{
    motion_plan_segment_t released;
    return planner_buffer_dequeue(&released);
}

/* Claim the next unclaimed planner block when it can start. */
static bool motion_begin_block(void)
{
    uint8_t queued = planner_buffer_count();
    motion_plan_segment_t* head;
    uint8_t segments;

    if (queued <= motion.inflight)
        return true;
    if (!planner_buffer_peek(motion.inflight, &head) ||
        !segment_buffer_count(&segment_buffer, &segments))
        return false;

    bool consumer_idle = segments == 0U && STEPPER_BufferedIdle();

    if (head->type == PLANNER_BLOCK_MOTION) {
        if (consumer_idle && !motion_start_gate(queued))
            return true;
        if (!planner_buffer_claim(&motion.plan))
            return false;
        motion.inflight++;
        motion.jog = bit_istrue(motion.plan.flags, GCODE_JOG_ACTION);
        return motion_prepare(&motion.plan.cruise);
    }

    /* Non-motion blocks run only after all earlier motion has stopped. */
    if (motion.inflight != 0U || !consumer_idle)
        return true;
    if (!planner_buffer_claim(&motion.plan))
        return false;

    switch (motion.plan.type) {
        case PLANNER_BLOCK_DWELL:
            motion.dwell_remaining =
                (uint64_t)((double)motion.plan.dwell_seconds * CORE_TIMER_FREQUENCY);
            motion.dwell_last = CORETIMER_CounterGet();
            motion.dwelling = true;
            cnc_runtime.state = STATE_CYCLE;
            return true;
        case PLANNER_BLOCK_ACCESSORY:
        case PLANNER_BLOCK_PROGRAM_FLOW:
            /* No spindle or coolant hardware is driven yet. */
            return motion_release_head();
        case PLANNER_BLOCK_COMMAND:
            /* Offsets were applied when the line was parsed; this saves them
             * once nothing is stepping, because a flash write stalls the CPU. */
            return SETTINGS_SaveToFlash(SETTINGS_GetCurrent()) && motion_release_head();
        default:
            return false;
    }
}

static bool motion_service_dwell(void)
{
    uint32_t now = CORETIMER_CounterGet();
    uint32_t elapsed = now - motion.dwell_last;

    motion.dwell_last = now;
    if ((uint64_t)elapsed < motion.dwell_remaining) {
        motion.dwell_remaining -= elapsed;
        return true;
    }
    motion.dwelling = false;
    return motion_release_head();
}

static bool motion_start_consumer(void)
{
    uint8_t queued;

    if (!segment_buffer_count(&segment_buffer, &queued))
        return false;
    if (queued == 0U || !STEPPER_BufferedIdle())
        return true;
    if (motion.producing && queued < MOTION_PRIME_SEGMENTS &&
        queued < SEGMENT_BUFFER_SIZE - 1U)
        return true;

    cnc_runtime.state = motion_run_state();
    motion_stats.loop_max = 0U;
    motion_stats.produce_max = 0U;
    motion_stats.queue_min = UINT32_MAX;
    motion_stats.last_call = 0U;
    return STEPPER_BufferedStart();
}

/* Build the braking path from the tail of the queued motion. The consumer keeps
 * running on what is already queued; braking starts where the queue ends. */
static bool motion_prepare_hold(void)
{
    static const E_AXIS axis[AXIS_COUNT] = {AXIS_X, AXIS_Y, AXIS_Z, AXIS_A};
    double scales[MOTION_HOLD_BLOCKS];
    double limits[MOTION_HOLD_BLOCKS];
    double entry_rate = 0.0;
    size_t count = 0U;
    size_t used;
    uint32_t frequency = TMR23_FrequencyGet();

    if (motion.producing) {
        motion.hold_moves[0] = motion.producer;
        scales[0] = (double)motion.plan.cruise.total_steps / motion.plan.cruise.path_length;
        limits[0] = 0.0;
        entry_rate = (double)frequency / (double)motion.producer.ramp.step_delay;
        if (entry_rate > motion.producer.step_rate)
            entry_rate = motion.producer.step_rate;
        count = 1U;
    } else if (motion.plan.type != PLANNER_BLOCK_MOTION ||
               motion.plan.cruise.exit_speed == 0.0) {
        return true;    /* The queued motion already ends at rest. */
    }

    size_t base = motion.producing ? motion.inflight - 1U : motion.inflight;
    for (; count < MOTION_HOLD_BLOCKS; count++) {
        motion_plan_segment_t* next;
        if (planner_buffer_count() <= base + count ||
            !planner_buffer_peek((uint32_t)(base + count), &next) ||
            next->type != PLANNER_BLOCK_MOTION)
            break;
        const motion_plan_t* cruise = &next->cruise;
        scales[count] = (double)cruise->total_steps / cruise->path_length;
        limits[count] = cruise->max_entry_speed;
        if (!STEPPER_PrepareMoveWithBoundaryRates(
                axis, cruise->axis_steps, cruise->nominal_step_rate,
                motion_limit_rate(cruise->entry_step_rate, cruise->nominal_step_rate),
                motion_limit_rate(cruise->exit_step_rate, cruise->nominal_step_rate),
                (double)cruise->max_acceleration_steps_per_s2, frequency,
                &motion.hold_moves[count]))
            return false;
    }
    if (count == 0U)
        return false;
    if (!motion.producing) {
        entry_rate = motion.plan.cruise.exit_speed * scales[0];
        if (entry_rate > motion.hold_moves[0].step_rate)
            entry_rate = motion.hold_moves[0].step_rate;
    }

    if (!STEPPER_PrepareHoldPath(motion.hold_moves, scales, limits, count,
                                 entry_rate, &used))
        return false;

    motion.hold_count = used;
    if (motion.producing) {
        motion.producer = motion.hold_moves[0];
        if (motion.remaining_delay > (uint32_t)motion.producer.ramp.step_delay)
            motion.remaining_delay = (uint32_t)motion.producer.ramp.step_delay;
        motion.hold_next = 1U;
    }
    return true;
}

/* Discard everything queued after a jog has stopped and resume from the real position. */
static bool motion_jog_flush(void)
{
    motion_reset();
    if (!GCODE_SynchronizePlanner())
        return false;
    cnc_runtime.suspend = 0U;
    cnc_runtime.state = STATE_IDLE;
    return true;
}

/* Returns false if the motion cannot be braked; the caller then stops hard. */
static bool motion_begin_hold(void)
{
    motion.hold_count = 0U;
    motion.hold_next = 0U;
    motion.resume_valid = false;

    if (motion.dwelling || STEPPER_BufferedIdle()) {
        if (motion.jog_cancel)
            return motion_jog_flush();
        motion.hold = MOTION_HOLD_PAUSE;
        bit_true(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE);
        return true;
    }

    motion.hold = MOTION_HOLD_BRAKE;
    return motion_prepare_hold();
}

static bool motion_claim_hold_block(void)
{
    if (!planner_buffer_claim(&motion.plan))
        return false;
    motion.inflight++;
    motion.producer = motion.hold_moves[motion.hold_next++];
    motion.remaining_delay = (uint32_t)motion.producer.ramp.step_delay;
    motion.producing = true;
    return true;
}

static bool motion_finish_hold(void)
{
    if (motion.jog_cancel)
        return motion_jog_flush();

    bool partial = motion.hold_count != 0U &&
        motion.producer.interpolation.completed < motion.producer.interpolation.master_steps;

    if (motion.inflight != (partial ? 1U : 0U))
        return false;
    if (partial) {
        motion.resume = motion.producer;
        motion.resume_valid = true;
    }
    if (motion.hold_count != 0U && !planner_buffer_restart())
        return false;

    bit_true(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE);
    return true;
}



static bool motion_service_hold(void)
{
    uint8_t queued;
    bool ok = motion_reap();

    if (ok && motion.producing)
        ok = motion_produce();
    if (ok && !motion.producing && motion.hold_next < motion.hold_count)
        ok = motion_claim_hold_block();
    if (!ok || !segment_buffer_count(&segment_buffer, &queued))
        return false;

    if (!motion.producing && motion.hold_next >= motion.hold_count &&
        queued == 0U && STEPPER_BufferedIdle())
        return motion_finish_hold();
    return true;
}

static bool motion_resume(void)
{
    if (motion.hold == MOTION_HOLD_BRAKE && motion.resume_valid) {
        if (!STEPPER_PrepareResume(&motion.resume))
            return false;
        bit_atomic_false(motion.resume.flags, STEPPER_HOLD_ACTIVE);
        motion.producer = motion.resume;
        motion.remaining_delay = (uint32_t)motion.producer.ramp.step_delay;
        motion.producing = true;
        motion.resume_valid = false;
    }
    if (motion.dwelling)
        motion.dwell_last = CORETIMER_CounterGet();

    motion.hold = MOTION_HOLD_NONE;
    cnc_runtime.suspend = 0U;
    cnc_runtime.state = STATE_CYCLE;
    return true;
}

/* ---- Homing ------------------------------------------------------------- */

static bool homing_limit_active(E_AXIS axis)
{
    return bit_atomic_istrue(cnc_runtime.limit_state, bit(axis));
}

static float homing_pulloff(void)
{
    float pulloff = SETTINGS_GetCurrent()->homing_pull_off;
    return (isfinite(pulloff) && pulloff > 0.0f) ? pulloff : MOTION_DEFAULT_PULLOFF;
}

/* Homing runs Z, then X, then Y, then A, one axis at a time. */
static bool homing_select_axis(void)
{
    static const E_AXIS order[] = {AXIS_Z, AXIS_X, AXIS_Y, AXIS_A};
    motion_homing_t* homing = &motion.homing;

    for (unsigned int i = 0U; i < sizeof(order) / sizeof(order[0]); i++) {
        if (bit_istrue(homing->remaining, bit(order[i]))) {
            homing->axis = order[i];
            bit_false(homing->remaining, bit(order[i]));
            homing->phase = homing_limit_active(order[i]) ? HOMING_PULLOFF_1 : HOMING_SEEK;
            homing->moving = false;
            homing->stopping = false;
            return true;
        }
    }
    return false;
}

static bool homing_start_phase(void)
{
    static const E_AXIS axes[AXIS_COUNT] = {AXIS_X, AXIS_Y, AXIS_Z, AXIS_A};
    const CNC_Settings* settings = SETTINGS_GetCurrent();
    motion_homing_t* homing = &motion.homing;
    bool approach = homing->phase == HOMING_SEEK || homing->phase == HOMING_LOCATE;
    bool positive = bit_isfalse(settings->homing_dir_mask, bit(homing->axis));
    double steps_per_mm = settings->steps_per_mm[homing->axis];
    double distance = homing->phase == HOMING_SEEK ? 1.5 * settings->max_travel[homing->axis] :
                      homing->phase == HOMING_LOCATE ? 2.0 * homing_pulloff() : homing_pulloff();
    double rate = homing->phase == HOMING_SEEK ? settings->homing_seek_rate :
                                                settings->homing_feed_rate;
    double rate_limit = settings->max_rate[homing->axis];
    uint32_t minimum = STEPPER_MinimumStepInterval();
    double steps = round(distance * steps_per_mm);

    if (!(steps >= 1.0 && steps <= (double)INT32_MAX) || !(rate > 0.0) ||
        !(steps_per_mm > 0.0) || !(settings->acceleration[homing->axis] > 0.0f) ||
        minimum == 0U)
        return false;
    if (rate_limit > 0.0 && rate > rate_limit)
        rate = rate_limit;

    int32_t axis_steps[AXIS_COUNT] = {0};
    axis_steps[homing->axis] = (positive == approach) ? (int32_t)steps : -(int32_t)steps;

    if (!STEPPER_PrepareMoveWithBoundaryRates(
            axes, axis_steps, rate / 60.0 * steps_per_mm, 0.0, 0.0,
            (double)settings->acceleration[homing->axis] * steps_per_mm,
            TMR23_FrequencyGet(), &motion.producer) ||
        motion.producer.ramp.min_delay < 1 ||
        (uint32_t)motion.producer.ramp.min_delay < minimum ||
        motion.producer.ramp.step_delay < motion.producer.ramp.min_delay)
        return false;

    motion.remaining_delay = (uint32_t)motion.producer.ramp.step_delay;
    motion.producing = true;
    homing->moving = true;
    return true;
}

/* Where the machine is once the axis sits just off its switch (GRBL convention). */
static void homing_set_position(void)
{
    const CNC_Settings* settings = SETTINGS_GetCurrent();
    E_AXIS axis = motion.homing.axis;
    bool positive = bit_isfalse(settings->homing_dir_mask, bit(axis));
    double pulloff = homing_pulloff();
    double position = positive ? -pulloff : -(double)settings->max_travel[axis] + pulloff;

    cnc_runtime.position_steps[axis] = (int32_t)lround(position * settings->steps_per_mm[axis]);
}

static bool motion_finish_homing(void)
{
    motion_reset();
    cnc_runtime.position_referenced = true;
    cnc_runtime.alarm_flags = 0U;
    cnc_runtime.suspend = 0U;
    if (!GCODE_SynchronizePlanner())
        return false;
    cnc_runtime.state = STATE_IDLE;
    return GCODE_MotionBlockAccepted();
}

static void motion_begin_homing(void)
{
    if (motion.homing.active || !STEPPER_BufferedIdle() || planner_buffer_count() != 0U ||
        (cnc_runtime.state != STATE_IDLE && cnc_runtime.state != STATE_ALARM))
        return;

    motion_reset();
    motion.homing.active = true;
    motion.homing.remaining = (uint8_t)(SETTINGS_GetCurrent()->homing_enable & LIMIT_AXIS_MASK);
    cnc_runtime.alarm_flags = 0U;
    cnc_runtime.state = STATE_HOMING;
    if (!homing_select_axis() && !motion_finish_homing())
        GCODE_ReportPlannerFault();
}

static void homing_start_wait(homing_phase_t phase)
{
    motion.homing.phase = phase;
    motion.homing.wait_last = CORETIMER_CounterGet();
    motion.homing.wait_remaining =  (uint64_t)SETTINGS_GetCurrent()->homing_debounce *
                                    (CORE_TIMER_FREQUENCY / 1000U);
}

/* Returns false on an internal fault; a homing failure raises its own alarm. */
static bool motion_service_homing(void)
{
    motion_homing_t* homing = &motion.homing;
    uint8_t queued;

    if (homing->phase >= HOMING_WAIT_AFTER_SEEK) {
        uint32_t now = CORETIMER_CounterGet();
        uint32_t elapsed = now - homing->wait_last;

        homing->wait_last = now;

        if ((uint64_t)elapsed < homing->wait_remaining) {
            homing->wait_remaining -= elapsed;
            return true;
        }

        homing->wait_remaining = 0U;

        switch (homing->phase) {
            case HOMING_WAIT_AFTER_SEEK:
                homing->phase = HOMING_PULLOFF_1;
                return true;

            case HOMING_WAIT_AFTER_LOCATE:
                homing->phase = HOMING_PULLOFF_2;
                return true;

            case HOMING_WAIT_AFTER_PULLOFF_1:
                if (homing_limit_active(homing->axis)) {
                    GCODE_ReportAlarm(GRBL_ALARM_HOMING_PULLOFF);
                    return true;
                }

                (void)segment_buffer_init(&segment_buffer);
                homing->phase = HOMING_LOCATE;
                return true;

            case HOMING_WAIT_AFTER_PULLOFF_2:
                if (homing_limit_active(homing->axis)) {
                    GCODE_ReportAlarm(GRBL_ALARM_HOMING_PULLOFF);
                    return true;
                }

                homing_set_position();
                return homing_select_axis() || motion_finish_homing();

            default:
                return false;
        }
    }

    bool approach = homing->phase == HOMING_SEEK ||
                    homing->phase == HOMING_LOCATE;

    if (homing->stopping) {
        if (!STEPPER_BufferedIdle())
            return true;

        (void)segment_buffer_init(&segment_buffer);
        motion.producing = false;
        homing->stopping = false;
        homing->moving = false;

        homing_start_wait(homing->phase == HOMING_SEEK
                            ? HOMING_WAIT_AFTER_SEEK
                            : HOMING_WAIT_AFTER_LOCATE);
        return true;
    }

    if (!homing->moving)
        return homing_start_phase();

    if (approach && homing_limit_active(homing->axis)) {
        STEPPER_StopMove();
        motion.producing = false;
        homing->stopping = true;
        return true;
    }

    if ((motion.producing && !motion_produce()) ||
        !motion_start_consumer() ||
        !segment_buffer_count(&segment_buffer, &queued))
        return false;

    if (motion.producing || queued != 0U || !STEPPER_BufferedIdle())
        return true;

    if (approach) {
        GCODE_ReportAlarm(GRBL_ALARM_HOMING_SEARCH);
        return true;
    }

    homing->moving = false;
    homing_start_wait(homing->phase == HOMING_PULLOFF_1
                      ? HOMING_WAIT_AFTER_PULLOFF_1
                      : HOMING_WAIT_AFTER_PULLOFF_2);
    return true;
}

/* ---- Planning ----------------------------------------------------------- */

static bool motion_plan_block(const gcode_motion_block* block)
{
    motion_plan_segment_t plan = {0};
    bool handled;

    switch (planner_create_plan(block, &plan)) {
        case PLANNER_RESULT_PLANNED:
        case PLANNER_RESULT_NO_MOTION:
            handled = GCODE_MotionBlockAccepted();
            break;
        case PLANNER_RESULT_INVALID_TARGET:
            handled = GCODE_MotionBlockRejected(GRBL_ERROR_INVALID_TARGET);
            break;
        case PLANNER_RESULT_UNSUPPORTED_MOTION:
            handled = GCODE_MotionBlockRejected(GRBL_ERROR_UNSUPPORTED);
            break;
        case PLANNER_RESULT_INVALID_FEED:
            handled = GCODE_MotionBlockRejected(GRBL_ERROR_NO_FEED);
            break;
        case PLANNER_RESULT_FULL:
        case PLANNER_RESULT_PENDING:
            return true;
        default:
            GCODE_ReportPlannerFault();
            return false;
    }

    if (!handled)
        GCODE_ReportPlannerFault();
    return handled;
}

static float motion_unit_scale(const gcode_motion_block* block, unsigned int axis)
{
    return (block->modal.units == G20 && !(axis == AXIS_A && A_AXIS_ROTARY)) ?
           MOTION_MM_PER_INCH : 1.0f;
}

/* A rapid to an absolute machine position, used by G28/G30. */
static void motion_machine_move(gcode_motion_block* move, const gcode_motion_block* base,
                                const float position[AXIS_COUNT])
{
    *move = *base;
    move->nonmodal_command = 0U;
    move->tool_length_command = 0U;
    move->modal.motion = G0;
    move->modal.units = G21;
    move->modal.distance = G90;
    move->flags = (uint8_t)((base->flags & GCODE_LINE_NUMBER_PRESENT) | GCODE_MACHINE_COORDINATES);
    move->axis_words = MOTION_ALL_AXES;
    move->arc_offset_words = 0U;
    memcpy(move->axis_values, position, sizeof(move->axis_values));
}

/* Offsets change at parse time so later lines see them; anything that must be
 * written to flash is saved by a barrier block once nothing is stepping. */
static void motion_plan_nonmodal(const gcode_motion_block* block)
{
    CNC_Settings* settings = SETTINGS_GetCurrent();
    motion_plan_segment_t plan = {0};
    float planned[AXIS_COUNT];
    float wcs[AXIS_COUNT];
    float g92[AXIS_COUNT];
    float tlo = SETTINGS_GetToolLengthOffset();
    uint16_t command = block->nonmodal_command;
    bool save = false;

    if (planner_buffer_count() + 3U > PLANNER_BUFFER_SIZE)
        return;     /* Try again when the queue has room. */
    if (!planner_buffer_position(planned) ||
        !SETTINGS_GetWorkCoordinateSystem(block->modal.wcs, &wcs[0], &wcs[1], &wcs[2], &wcs[3])) {
        GCODE_ReportPlannerFault();
        return;
    }
    SETTINGS_GetG92Offset(&g92[0], &g92[1], &g92[2], &g92[3]);

    if (block->tool_length_command != 0U) {
        settings->tool_length_offset = block->tool_length_command == G43_1 ?
            block->axis_values[AXIS_Z] * motion_unit_scale(block, AXIS_Z) : 0.0f;
        save = true;
    } else if (command == G92) {
        for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++) {
            if (bit_isfalse(block->axis_words, bit(axis)))
                continue;
            g92[axis] = planned[axis] - wcs[axis] - (axis == AXIS_Z ? tlo : 0.0f) -
                        block->axis_values[axis] * motion_unit_scale(block, axis);
        }
        SETTINGS_SetG92Offset(g92[0], g92[1], g92[2], g92[3]);
    } else if (command == G92_1) {
        SETTINGS_SetG92Offset(0.0f, 0.0f, 0.0f, 0.0f);
    } else if (command == G10) {
        uint8_t index = block->parameter_p == 0.0f ? block->modal.wcs :
                        (uint8_t)(block->parameter_p - 1.0f);
        float target[AXIS_COUNT];

        if (!SETTINGS_GetWorkCoordinateSystem(index, &target[0], &target[1], &target[2], &target[3])) {
            (void)GCODE_MotionBlockRejected(GRBL_ERROR_INVALID_TARGET);
            return;
        }
        for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++) {
            if (bit_isfalse(block->axis_words, bit(axis)))
                continue;
            float value = block->axis_values[axis] * motion_unit_scale(block, axis);
            target[axis] = block->parameter_l == 2.0f ? value :
                planned[axis] - g92[axis] - (axis == AXIS_Z ? tlo : 0.0f) - value;
        }
        (void)SETTINGS_SetWorkCoordinateSystem(index, target[0], target[1], target[2], target[3]);
        save = true;
    } else if (command == G28_1 || command == G30_1) {
        memcpy(command == G28_1 ? settings->g28_position : settings->g30_position,
               planned, sizeof(planned));
        save = true;
    } else if (command == G28 || command == G30) {
        float stored[AXIS_COUNT];
        gcode_motion_block move;
        planner_result_t result;

        if (command == G28)
            SETTINGS_GetG28Position(stored);
        else
            SETTINGS_GetG30Position(stored);
        if (block->axis_words != 0U) {
            move = *block;
            move.nonmodal_command = 0U;
            move.modal.motion = G0;
            result = planner_create_plan(&move, &plan);
            if (result != PLANNER_RESULT_PLANNED && result != PLANNER_RESULT_NO_MOTION) {
                (void)GCODE_MotionBlockRejected(GRBL_ERROR_INVALID_TARGET);
                return;
            }
        }
        motion_machine_move(&move, block, stored);
        result = planner_create_plan(&move, &plan);
        if (result != PLANNER_RESULT_PLANNED && result != PLANNER_RESULT_NO_MOTION) {
            GCODE_ReportPlannerFault();
            return;
        }
    } else {
        (void)GCODE_MotionBlockRejected(GRBL_ERROR_UNSUPPORTED);
        return;
    }

    if (save) {
        motion_plan_segment_t barrier = {0};

        barrier.type = PLANNER_BLOCK_COMMAND;
        barrier.line_number = block->line_number;
        if (!planner_buffer_enqueue(&barrier)) {
            GCODE_ReportPlannerFault();
            return;
        }
    }
    if (!GCODE_MotionBlockAccepted())
        GCODE_ReportPlannerFault();
}

/* An arc is queued as short straight blocks, a few per call, while the
 * parser's line stays undecided; it is accepted when the last one is queued. */
static void motion_service_arc(const gcode_motion_block* block)
{
    motion_arc_t* arc = &motion.arc;
    motion_plan_segment_t plan = {0};

    if (!arc->active) {
        float start[AXIS_COUNT];
        float target[AXIS_COUNT];

        if (block->modal.feed_mode == G93) {
            (void)GCODE_MotionBlockRejected(GRBL_ERROR_UNSUPPORTED);
            return;
        }
        if (!planner_buffer_position(start) ||
            GCODE_CalculateMotionTarget(block, start, target) != MOTION_TARGET_OK ||
            !ARC_Prepare(&arc->geometry, block, start, target,
                         SETTINGS_GetCurrent()->arc_tolerance)) {
            (void)GCODE_MotionBlockRejected(GRBL_ERROR_INVALID_TARGET);
            return;
        }
        arc->block = *block;
        arc->index = 0U;
        arc->active = true;
    }

    for (unsigned int batch = 0U; batch < MOTION_ARC_BATCH && arc->index < arc->geometry.segments; batch++) {
        gcode_motion_block segment = arc->block;

        ARC_SegmentEnd(&arc->geometry, arc->index + 1U, segment.axis_values);
        segment.modal.motion = G1;
        segment.modal.units = G21;
        segment.modal.distance = G90;
        segment.flags = (uint8_t)((arc->block.flags & GCODE_LINE_NUMBER_PRESENT) |
                                  GCODE_MACHINE_COORDINATES);
        segment.axis_words = MOTION_ALL_AXES;
        segment.arc_offset_words = 0U;

        planner_result_t result = planner_create_plan(&segment, &plan);
        if (result == PLANNER_RESULT_FULL)
            return;
        if (result != PLANNER_RESULT_PLANNED && result != PLANNER_RESULT_NO_MOTION) {
            GCODE_ReportPlannerFault();
            return;
        }
        arc->index++;
    }

    if (arc->index >= arc->geometry.segments) {
        arc->active = false;
        if (!GCODE_MotionBlockAccepted())
            GCODE_ReportPlannerFault();
    }
}

static void motion_service_pending_block(void)
{
    gcode_motion_block block;

    if (GCODE_CurrentMotionBlock(&block) != 0)
        return;

    if (block.system_command == GCODE_SYSTEM_HOME) {
        motion_begin_homing();
        return;
    }
    if (cnc_runtime.state == STATE_ALARM)
        return;
    if (block.nonmodal_command != 0U || block.tool_length_command != 0U) {
        motion_plan_nonmodal(&block);
        return;
    }
    if (block.modal.motion == G2 || block.modal.motion == G3) {
        if (block.axis_words != 0U) {
            motion_service_arc(&block);
            return;
        }
        /* A line without axis words only changes modes or runs an action. */
        block.modal.motion = G80;
    }
    (void)motion_plan_block(&block);
}

void GCODE_ServiceMotion(void)
{
    motion_stats_pass();
    motion_service_pending_block();

    if (bit_atomic_istrue(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM))
        return;

    if (motion.homing.active) {
        if (!motion_service_homing())
            GCODE_ReportPlannerFault();
        return;
    }

    bool stopping_jog = cnc_runtime.state == STATE_JOG && motion.hold != MOTION_HOLD_NONE;
    if (cnc_runtime.state == STATE_HOLD || stopping_jog) {
        if (motion.hold == MOTION_HOLD_BRAKE &&
            (stopping_jog || bit_isfalse(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE)) &&
            !motion_service_hold())
            GCODE_ReportPlannerFault();
        return;
    }
    if (cnc_runtime.state != STATE_IDLE && cnc_runtime.state != STATE_CYCLE &&
        cnc_runtime.state != STATE_JOG)
        return;

    bool ok = motion_reap();

    if (ok && motion.dwelling)
        ok = motion_service_dwell();
    else if (ok) {
        if (motion.producing)
            ok = motion_produce();
        if (ok && !motion.producing)
            ok = motion_begin_block();
        if (ok)
            ok = motion_start_consumer();
    }
    if (!ok) {
        GCODE_ReportPlannerFault();
        return;
    }

    uint8_t queued;
    if ((cnc_runtime.state == STATE_CYCLE || cnc_runtime.state == STATE_JOG) &&
        !motion.producing && !motion.dwelling &&
        motion.inflight == 0U && planner_buffer_count() == 0U &&
        segment_buffer_count(&segment_buffer, &queued) && queued == 0U &&
        STEPPER_BufferedIdle()) {
        cnc_runtime.state = STATE_IDLE;
        motion.last_count = 0U;
        motion.jog = false;
    }
}

bool GCODE_HandleCycleStart(void)
{
    if (bit_atomic_istrue(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM))
        return false;
    if (CNC_ExecuteTake(EXEC_CYCLE_START) == 0U)
        return true;

    if (cnc_runtime.state == STATE_HOLD &&
        bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE) &&
        !motion_resume()) {
        GCODE_ReportPlannerFault();
        return false;
    }
    return true;
}

bool GCODE_HandleCycleStop(void)
{
    if (bit_atomic_istrue(cnc_runtime.execute, EXEC_RESET | EXEC_ALARM))
        return false;

    (void)CNC_ExecuteTake(EXEC_CYCLE_STOP);
    if (CNC_ExecuteTake(EXEC_FEED_HOLD) != 0U) {
        if (cnc_runtime.state == STATE_CYCLE) {
            cnc_runtime.suspend = 0U;
            cnc_runtime.state = STATE_HOLD;
            if (!motion_begin_hold()) {
                /* No braking path exists: stop hard and require a reset. */
                GCODE_EnterCriticalAlarm();
                return false;
            }
        } else if (cnc_runtime.state == STATE_JOG && motion.hold == MOTION_HOLD_NONE) {
            /* Feed hold and jog cancel both stop a jog and discard the rest of it. */
            motion.jog_cancel = true;
            if (!motion_begin_hold()) {
                GCODE_EnterCriticalAlarm();
                return false;
            }
        }
    }
    return true;
}

bool GCODE_QueuePendingCommand(void)
{
    gcode_motion_block block;
    motion_plan_segment_t entry = {0};

    if (GCODE_CurrentMotionBlock(&block) != 0)
        return true;
    if (cnc_runtime.state == STATE_ALARM &&
        block.system_command != GCODE_SYSTEM_HOME)
        return false;

    entry.type = PLANNER_BLOCK_COMMAND;
    entry.line_number = block.line_number;
    entry.flags = block.flags & GCODE_LINE_NUMBER_PRESENT;
    entry.command = block;
    if (!planner_buffer_enqueue(&entry))
        return true;
    if (!GCODE_MotionBlockAccepted()) {
        GCODE_ReportPlannerFault();
        return false;
    }
    return true;
}

bool GCODE_ServicePendingMotion(void)
{
    if (cnc_runtime.state == STATE_ALARM)
        return false;

    gcode_motion_block block;

    if (GCODE_CurrentMotionBlock(&block) != 0)
        return true;
    return motion_plan_block(&block);
}
