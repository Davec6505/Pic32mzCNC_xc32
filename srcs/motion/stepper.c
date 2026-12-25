#include "stepper.h"
#include "kinematics.h"
#include "peripheral/ocr.h"
#include "peripheral/pins.h"

#include <math.h>

#define STEPPER_EVENT_HOLD_REQUEST bit(0)
#define STEPPER_EVENT_HOLD_DECEL   bit(1)
#define STEPPER_EVENT_FAULT        bit(2)
#define STEPPER_EVENT_IDLE_DISABLE bit(3)
#define STEPPER_FOLLOWER_MARGIN_TICKS 2
#define STEPPER_MIN_LOW_TICKS 2
#define STEPPER_CORE_TICK_MS 10U
#define STEPPER_IDLE_KEEP_ENABLED 255U
#define STEPPER_TIME_HALF_RANGE 0x80000000U

typedef struct {
    volatile uint32_t* set;
    volatile uint32_t* clear;
    uint32_t mask;
} stepper_pin_t;

typedef struct {
    stepper_pin_t direction;
    stepper_pin_t enable;
} stepper_axis_pins_t;

static const stepper_axis_pins_t stepper_pins[AXIS_COUNT] = {
    { { &DIR_StepX_Set, &DIR_StepX_Clear, DIR_StepX_Mask },
      { &EN_StepX_Set, &EN_StepX_Clear, EN_StepX_Mask } },
    { { &DIR_StepY_Set, &DIR_StepY_Clear, DIR_StepY_Mask },
      { &EN_StepY_Set, &EN_StepY_Clear, EN_StepY_Mask } },
    { { &DIR_StepZ_Set, &DIR_StepZ_Clear, DIR_StepZ_Mask },
      { &EN_StepZ_Set, &EN_StepZ_Clear, EN_StepZ_Mask } },
    { { &DIR_StepA_Set, &DIR_StepA_Clear, DIR_StepA_Mask },
      { &EN_StepA_Set, &EN_StepA_Clear, EN_StepA_Mask } }
};

typedef struct {
    stepper_interpolation_t interpolation;
    stepper_ramp_t ramp;
    uint32_t ramp_origin;
    double step_rate;
    double acceleration;
    uint16_t pulse_ticks;
    uint16_t initial_delay;
    int8_t direction[AXIS_COUNT];
    uint8_t axis_mask;
    uint8_t enabled_axes;
    uint8_t pending_axes;
    uint8_t events;
    bool enable_invert;
    uint32_t idle_delay_ms;
    uint32_t idle_deadline;
} stepper_executor_t;

static volatile stepper_executor_t stepper_executor;

static void stepper_write_pin(const stepper_pin_t* pin, bool high)
{
    if (high)
        *pin->set = pin->mask;
    else
        *pin->clear = pin->mask;
}

static void stepper_enable_axis(E_AXIS axis, bool enable, bool inverted)
{
    stepper_write_pin(&stepper_pins[axis].enable, (!enable) != inverted);
}

static void stepper_stop_outputs(void)
{
    uint8_t axes = stepper_executor.axis_mask;
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        if (bit_istrue(axes, bit(axis)))
            (void)OCR_StopAxis((E_AXIS)axis);
    }
}

static void stepper_disable_drivers(void)
{
    uint8_t axes = stepper_executor.enabled_axes;
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        if (bit_istrue(axes, bit(axis)))
            stepper_enable_axis((E_AXIS)axis, false, stepper_executor.enable_invert);
    }
    stepper_executor.enabled_axes = 0U;
}

static void stepper_fault(void)
{
    stepper_stop_outputs();
    stepper_disable_drivers();
    cnc_runtime.position_referenced = false;
    cnc_runtime.state = STATE_ALARM;
    bit_true(stepper_executor.events, STEPPER_EVENT_FAULT);
}

static bool stepper_arm_next(bool start_master)
{
    stepper_interpolation_t interpolation = stepper_executor.interpolation;
    uint8_t axes;
    if (STEPPER_InterpolationNext(&interpolation, &axes) !=
        STEPPER_INTERPOLATION_STEP)
        return false;

    int32_t delay = stepper_executor.ramp.step_delay;
    uint16_t pulse = stepper_executor.pulse_ticks;
    if (delay > UINT16_MAX ||
        delay < (int32_t)pulse + STEPPER_FOLLOWER_MARGIN_TICKS + STEPPER_MIN_LOW_TICKS)
        return false;

    E_AXIS master = interpolation.master_axis;
    E_AXIS follower = interpolation.follower_axis;
    stepper_executor.interpolation = interpolation;
    stepper_executor.pending_axes = axes;

    if (start_master) {
        if (!OCR_StartMaster(master, (uint16_t)delay,
                             (uint16_t)stepper_executor.ramp.min_delay, pulse))
            return false;
    } else if (!OCR_UpdateMaster(master, (uint16_t)delay)) {
        return false;
    }

    return bit_isfalse(axes, bit(follower)) ||
           OCR_ArmFollower(master, follower, pulse);
}

stepper_start_result_t STEPPER_StartDirect(const int32_t axis_steps[AXIS_COUNT],
                                          double step_rate, double acceleration,
                                          uint16_t pulse_ticks,
                                          uint8_t direction_invert,
                                          bool enable_invert,
                                          uint32_t idle_delay_ms)
{
    if (axis_steps == NULL || pulse_ticks == 0U || idle_delay_ms > STEPPER_IDLE_KEEP_ENABLED)
        return STEPPER_START_INVALID;

    E_AXIS axes[2] = { AXIS_X, AXIS_Y };
    uint32_t counts[2] = {0U, 0U};
    uint8_t axis_mask = 0U;
    unsigned int moving = 0U;
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        if (axis_steps[axis] == 0)
            continue;
        if (moving == 2U)
            return STEPPER_START_INVALID;
        int64_t target = (int64_t)cnc_runtime.position_steps[axis] + axis_steps[axis];
        if (target < INT32_MIN || target > INT32_MAX)
            return STEPPER_START_INVALID;
        axes[moving] = (E_AXIS)axis;
        counts[moving] = (uint32_t)(axis_steps[axis] < 0 ?
            -(int64_t)axis_steps[axis] : axis_steps[axis]);
        bit_true(axis_mask, bit(axis));
        moving++;
    }
    if (moving == 0U)
        return STEPPER_START_NO_MOTION;
    if (moving == 1U)
        axes[1] = axes[0] == AXIS_X ? AXIS_Y : AXIS_X;

    stepper_interpolation_t interpolation;
    stepper_ramp_t ramp;
    if (!STEPPER_InterpolationInitialize(&interpolation, axes[0], counts[0],
                                         axes[1], counts[1]) ||
        !STEPPER_PrepareRamp(interpolation.master_steps, step_rate, acceleration,
                             OCR_TIMER_FREQUENCY, &ramp) ||
        ramp.min_delay < (int32_t)pulse_ticks + STEPPER_FOLLOWER_MARGIN_TICKS +
                         STEPPER_MIN_LOW_TICKS ||
        !OCR_MasterTimingSupported((uint16_t)ramp.min_delay, pulse_ticks))
        return STEPPER_START_INVALID;

    uint32_t interrupt_state = __builtin_disable_interrupts();
    if (cnc_runtime.state != STATE_IDLE) {
        __builtin_mtc0(12, 0, interrupt_state);
        return STEPPER_START_BUSY;
    }

    if (stepper_executor.enabled_axes != 0U &&
        stepper_executor.enable_invert != enable_invert)
        stepper_disable_drivers();

    stepper_executor.interpolation = interpolation;
    stepper_executor.ramp = ramp;
    stepper_executor.ramp_origin = 0U;
    stepper_executor.step_rate = step_rate;
    stepper_executor.acceleration = acceleration;
    stepper_executor.pulse_ticks = pulse_ticks;
    stepper_executor.initial_delay = (uint16_t)ramp.step_delay;
    stepper_executor.axis_mask = axis_mask;
    stepper_executor.pending_axes = 0U;
    bit_false(stepper_executor.events, STEPPER_EVENT_HOLD_REQUEST |
                                       STEPPER_EVENT_HOLD_DECEL |
                                       STEPPER_EVENT_IDLE_DISABLE);
    stepper_executor.enable_invert = enable_invert;
    stepper_executor.idle_delay_ms = idle_delay_ms;

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        if (bit_isfalse(axis_mask, bit(axis)))
            continue;
        bool negative = axis_steps[axis] < 0;
        stepper_executor.direction[axis] = negative ? -1 : 1;
        stepper_write_pin(&stepper_pins[axis].direction,
                          negative != bit_istrue(direction_invert, bit(axis)));
        stepper_enable_axis((E_AXIS)axis, true, enable_invert);
        bit_true(stepper_executor.enabled_axes, bit(axis));
    }

    cnc_runtime.state = STATE_CYCLE;
    bool started = OCR_ClearInterrupt(interpolation.master_axis) &&
                   OCR_EnableInterrupt(interpolation.master_axis) &&
                   stepper_arm_next(true);
    if (!started)
        stepper_fault();
    __builtin_mtc0(12, 0, interrupt_state);
    return started ? STEPPER_START_OK : STEPPER_START_INVALID;
}

void STEPPER_InterruptHandler(E_AXIS axis)
{
    if (!OCR_ClearInterrupt(axis))
        return;
    if (cnc_runtime.state != STATE_CYCLE ||
        axis != stepper_executor.interpolation.master_axis)
        return;

    uint8_t pending = stepper_executor.pending_axes;
    E_AXIS follower = stepper_executor.interpolation.follower_axis;
    if (bit_istrue(pending, bit(follower)) && !OCR_FollowerComplete(follower)) {
        stepper_fault();
        return;
    }
    for (unsigned int i = 0; i < AXIS_COUNT; i++) {
        if (bit_istrue(pending, bit(i)))
            cnc_runtime.position_steps[i] += stepper_executor.direction[i];
    }
    stepper_executor.pending_axes = 0U;

    stepper_interpolation_t interpolation = stepper_executor.interpolation;
    if (interpolation.completed == interpolation.master_steps) {
        if (!OCR_StopMasterAfterPulse(axis)) {
            stepper_fault();
            return;
        }
        stepper_stop_outputs();
        cnc_runtime.state = STATE_IDLE;
        if (stepper_executor.idle_delay_ms == 0U)
            stepper_disable_drivers();
        else if (stepper_executor.idle_delay_ms < STEPPER_IDLE_KEEP_ENABLED) {
            // The first 10 ms clock tick may occur immediately after the move.
            stepper_executor.idle_deadline = global_clk.millis +
                (stepper_executor.idle_delay_ms + STEPPER_CORE_TICK_MS - 1U) /
                STEPPER_CORE_TICK_MS + 1U;
            bit_true(stepper_executor.events, STEPPER_EVENT_IDLE_DISABLE);
        }
        return;
    }

    stepper_ramp_t ramp = stepper_executor.ramp;
    if (bit_istrue(stepper_executor.events, STEPPER_EVENT_HOLD_DECEL) &&
        ramp.state == STEPPER_RAMP_STOP) {
        if (!OCR_StopMasterAfterPulse(axis)) {
            stepper_fault();
            return;
        }
        stepper_stop_outputs();
        bit_false(stepper_executor.events, STEPPER_EVENT_HOLD_REQUEST | STEPPER_EVENT_HOLD_DECEL);
        cnc_runtime.state = STATE_HOLD;
        return;
    }

    if (bit_istrue(stepper_executor.events, STEPPER_EVENT_HOLD_REQUEST) &&
        bit_isfalse(stepper_executor.events, STEPPER_EVENT_HOLD_DECEL)) {
        if (ramp.state != STEPPER_RAMP_DECEL && ramp.state != STEPPER_RAMP_STOP) {
            uint32_t decel_count = ramp.state == STEPPER_RAMP_ACCEL ?
                (uint32_t)ramp.accel_count : ramp.max_step_limit;
            if (decel_count < 2U) {
                if (!OCR_StopMasterAfterPulse(axis)) {
                    stepper_fault();
                    return;
                }
                stepper_stop_outputs();
                bit_false(stepper_executor.events, STEPPER_EVENT_HOLD_REQUEST);
                cnc_runtime.state = STATE_HOLD;
                return;
            }
            if (decel_count > (uint32_t)INT32_MAX - 1U)
                decel_count = (uint32_t)INT32_MAX - 1U;
            ramp.accel_count = -(int32_t)(decel_count + 1U);
            ramp.remainder = 0;
            ramp.state = STEPPER_RAMP_DECEL;
        }
        bit_true(stepper_executor.events, STEPPER_EVENT_HOLD_DECEL);
    }

    ramp.step_count = interpolation.completed - stepper_executor.ramp_origin;
    if (!STEPPER_AdvanceRamp(&ramp)) {
        stepper_fault();
        return;
    }
    if (ramp.step_delay > stepper_executor.initial_delay)
        ramp.step_delay = stepper_executor.initial_delay;
    stepper_executor.ramp = ramp;
    if (!stepper_arm_next(false))
        stepper_fault();
}

void STEPPER_RequestHold(void)
{
    uint32_t interrupt_state = __builtin_disable_interrupts();
    if (cnc_runtime.state == STATE_CYCLE)
        bit_true(stepper_executor.events, STEPPER_EVENT_HOLD_REQUEST);
    __builtin_mtc0(12, 0, interrupt_state);
}

bool STEPPER_Resume(void)
{
    if (cnc_runtime.state != STATE_HOLD)
        return false;
    stepper_interpolation_t interpolation = stepper_executor.interpolation;
    uint32_t remaining = interpolation.master_steps - interpolation.completed;
    stepper_ramp_t ramp;
    if (!STEPPER_PrepareRamp(remaining, stepper_executor.step_rate,
                             stepper_executor.acceleration, OCR_TIMER_FREQUENCY,
                             &ramp))
        return false;
    uint32_t interrupt_state = __builtin_disable_interrupts();
    if (cnc_runtime.state != STATE_HOLD) {
        __builtin_mtc0(12, 0, interrupt_state);
        return false;
    }
    stepper_executor.ramp = ramp;
    stepper_executor.ramp_origin = interpolation.completed;
    stepper_executor.initial_delay = (uint16_t)ramp.step_delay;
    bit_false(stepper_executor.events, STEPPER_EVENT_HOLD_REQUEST | STEPPER_EVENT_HOLD_DECEL |
                                       STEPPER_EVENT_IDLE_DISABLE);
    cnc_runtime.state = STATE_CYCLE;
    bool started = OCR_ClearInterrupt(interpolation.master_axis) &&
                   OCR_EnableInterrupt(interpolation.master_axis) &&
                   stepper_arm_next(true);
    if (!started)
        stepper_fault();
    __builtin_mtc0(12, 0, interrupt_state);
    return started;
}

bool STEPPER_Abort(void)
{
    uint32_t interrupt_state = __builtin_disable_interrupts();
    bool active = cnc_runtime.state == STATE_CYCLE || cnc_runtime.state == STATE_HOLD;
    stepper_stop_outputs();
    stepper_disable_drivers();
    if (active)
        cnc_runtime.position_referenced = false;
    bit_false(stepper_executor.events, STEPPER_EVENT_HOLD_REQUEST | STEPPER_EVENT_HOLD_DECEL |
                                       STEPPER_EVENT_IDLE_DISABLE);
    __builtin_mtc0(12, 0, interrupt_state);
    return active;
}

bool STEPPER_TakeFault(void)
{
    uint32_t interrupt_state = __builtin_disable_interrupts();
    bool fault = bit_istrue(stepper_executor.events, STEPPER_EVENT_FAULT);
    bit_false(stepper_executor.events, STEPPER_EVENT_FAULT);
    __builtin_mtc0(12, 0, interrupt_state);
    return fault;
}

void STEPPER_ServiceIdle(void)
{
    uint32_t interrupt_state = __builtin_disable_interrupts();
    if (cnc_runtime.state == STATE_IDLE &&
        bit_istrue(stepper_executor.events, STEPPER_EVENT_IDLE_DISABLE) &&
        (uint32_t)(global_clk.millis - stepper_executor.idle_deadline) < STEPPER_TIME_HALF_RANGE) {
        stepper_disable_drivers();
        bit_false(stepper_executor.events, STEPPER_EVENT_IDLE_DISABLE);
    }
    __builtin_mtc0(12, 0, interrupt_state);
}

bool STEPPER_PrepareRamp(uint32_t steps, double step_rate,
                         double acceleration, uint32_t timer_frequency,
                         stepper_ramp_t* ramp)
{
    if (ramp == NULL || steps == 0U || timer_frequency == 0U ||
        !isfinite(step_rate) || step_rate <= 0.0 ||
        !isfinite(acceleration) || acceleration <= 0.0)
        return false;

    double minimum_delay = ceil((double)timer_frequency / step_rate);
    uint16_t initial_delay;
    if (!isfinite(minimum_delay) || minimum_delay < 1.0 ||
        minimum_delay > UINT16_MAX ||
        !KINEMATICS_CalculateInitialDelay(timer_frequency, acceleration,
                                          &initial_delay))
        return false;

    double speed_limit = floor(step_rate * step_rate / (2.0 * acceleration));
    if (!isfinite(speed_limit))
        return false;

    uint32_t max_step_limit;
    if (speed_limit < 1.0)
        max_step_limit = 1U;
    else if (speed_limit >= (double)steps)
        max_step_limit = steps;
    else
        max_step_limit = (uint32_t)speed_limit;

    uint32_t decel_steps = min(steps / 2U, max_step_limit);
    if (decel_steps > INT32_MAX)
        return false;

    stepper_ramp_t next = {0};
    next.min_delay = (int32_t)minimum_delay;
    next.step_delay = max((int32_t)initial_delay, next.min_delay);
    next.state = next.step_delay == next.min_delay ?
        STEPPER_RAMP_RUN : STEPPER_RAMP_ACCEL;
    next.accel_count = 1;
    next.max_step_limit = max_step_limit;
    next.decel_start = steps - decel_steps;
    next.decel_val = -(int32_t)decel_steps;
    *ramp = next;
    return true;
}

static bool stepper_calculate_delay(stepper_ramp_t* ramp)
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

bool STEPPER_AdvanceRamp(stepper_ramp_t* ramp)
{
    if (ramp == NULL)
        return false;

    stepper_ramp_t next = *ramp;
    switch (next.state) {
        case STEPPER_RAMP_STOP:
            break;
        case STEPPER_RAMP_ACCEL:
            if (next.min_delay <= 0 || !stepper_calculate_delay(&next))
                return false;
            if (next.step_delay <= next.min_delay)
                next.step_delay = next.min_delay;
            if (next.step_count > next.max_step_limit)
                next.state = STEPPER_RAMP_RUN;
            if (next.step_count >= next.decel_start) {
                next.accel_count = next.decel_val;
                next.remainder = 0;
                next.state = STEPPER_RAMP_DECEL;
            }
            break;
        case STEPPER_RAMP_RUN:
            if (next.min_delay <= 0)
                return false;
            next.step_delay = next.min_delay;
            if (next.step_count >= next.decel_start) {
                next.accel_count = next.decel_val;
                next.remainder = 0;
                next.state = STEPPER_RAMP_DECEL;
            }
            break;
        case STEPPER_RAMP_DECEL:
            if (!stepper_calculate_delay(&next))
                return false;
            if (next.accel_count >= -1)
                next.state = STEPPER_RAMP_STOP;
            break;
        default:
            return false;
    }

    *ramp = next;
    return true;
}

bool STEPPER_InterpolationInitialize(stepper_interpolation_t* interpolation,
                                     E_AXIS axis_a, uint32_t steps_a,
                                     E_AXIS axis_b, uint32_t steps_b)
{
    if (interpolation == NULL ||
        (unsigned int)axis_a >= AXIS_COUNT ||
        (unsigned int)axis_b >= AXIS_COUNT ||
        axis_a == axis_b || (steps_a == 0U && steps_b == 0U))
        return false;

    stepper_interpolation_t next;
    if (steps_a >= steps_b) {
        next.master_axis = axis_a;
        next.follower_axis = axis_b;
        next.master_steps = steps_a;
        next.follower_steps = steps_b;
    } else {
        next.master_axis = axis_b;
        next.follower_axis = axis_a;
        next.master_steps = steps_b;
        next.follower_steps = steps_a;
    }
    next.completed = 0U;
    next.error = 2 * ((int64_t)next.follower_steps - next.master_steps);
    *interpolation = next;
    return true;
}

stepper_interpolation_result_t STEPPER_InterpolationNext(
    stepper_interpolation_t* interpolation, uint8_t* axes)
{
    if (interpolation == NULL || axes == NULL ||
        (unsigned int)interpolation->master_axis >= AXIS_COUNT ||
        (unsigned int)interpolation->follower_axis >= AXIS_COUNT ||
        interpolation->master_axis == interpolation->follower_axis ||
        interpolation->master_steps == 0U ||
        interpolation->follower_steps > interpolation->master_steps ||
        interpolation->completed > interpolation->master_steps ||
        interpolation->error < -2 * (int64_t)interpolation->master_steps ||
        interpolation->error >= 2 * (int64_t)interpolation->master_steps)
        return STEPPER_INTERPOLATION_ERROR;

    if (interpolation->completed == interpolation->master_steps)
        return STEPPER_INTERPOLATION_COMPLETE;

    uint8_t next_axes = (uint8_t)bit(interpolation->master_axis);
    if (interpolation->error < 0) {
        interpolation->error += 2 * (int64_t)interpolation->follower_steps;
    } else {
        bit_true(next_axes, bit(interpolation->follower_axis));
        interpolation->error += 2 * ((int64_t)interpolation->follower_steps -
                                     interpolation->master_steps);
    }
    interpolation->completed++;
    *axes = next_axes;
    return STEPPER_INTERPOLATION_STEP;
}