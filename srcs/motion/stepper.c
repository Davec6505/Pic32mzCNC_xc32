#include "stepper.h"
#include "kinematics.h"

#include <math.h>
#include "pins.h"
#include "tmr23.h"
#include "tmr4.h"
#include "settings.h"

stepper_move_t stepper_move;

static bool STEPPER_CalculateDelay(stepper_ramp_t* ramp);

static void STEPPER_Timer3Callback(uint32_t status, uintptr_t context){
    stepper_move_t* move = (stepper_move_t*)context;
    uint8_t axes = 0U;
    (void)status;

    if (TMR4_IsRunning()) {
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

            for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++) {
                if (bit_istrue(axes, bit(axis))) {
                    if ((move->direction[axis] != 1 && move->direction[axis] != -1) ||
                        (move->direction[axis] == 1 && cnc_runtime.position_steps[axis] == INT32_MAX) ||
                        (move->direction[axis] == -1 && cnc_runtime.position_steps[axis] == INT32_MIN)) {
                        TMR23_Stop();
                        CNC_ExecuteSet(EXEC_ALARM);
                        return;
                    }
                }
            }
 
            // Handle step
            if (bit_istrue(axes, bit(AXIS_X))) StepX_Set();
            if (bit_istrue(axes, bit(AXIS_Y))) StepY_Set();
            if (bit_istrue(axes, bit(AXIS_Z))) StepZ_Set();
            #if defined(_A_PIN)
            if (bit_istrue(axes, bit(AXIS_A))) StepA_Set();
            #endif
            TMR4_Start();
            move->ramp.step_count++;
            /** Update the position of each axis based on the direction */
            for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++) {
                if (bit_istrue(axes, bit(axis)))
                    cnc_runtime.position_steps[axis] += move->direction[axis];
            }

            if (!STEPPER_AdvanceRamp(&move->ramp)) {
                TMR23_Stop();
                CNC_ExecuteSet(EXEC_ALARM);
                break;
            }

            if (move->interpolation.completed == move->interpolation.master_steps) {
                TMR23_Stop();

                if (move->ramp.state != STOP)
                    CNC_ExecuteSet(EXEC_ALARM);
                break;
            }

            if (move->ramp.state == STOP || move->ramp.step_delay < 2) {
                TMR23_Stop();
                CNC_ExecuteSet(EXEC_ALARM);
                break;
            }

            TMR23_PeriodSet((uint32_t)move->ramp.step_delay - 1U);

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
bool STEPPER_PrepareMove(const E_AXIS axis[AXIS_COUNT], const int32_t axis_steps[AXIS_COUNT], double step_rate,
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

    if (!KINEMATICS_PrepareRamp(next.interpolation.master_steps,
                                step_rate, acceleration, timer_frequency,
                                &next.ramp))
        return false;

    *move = next;
    return true;


}




bool  STEPPER_AdvanceRamp(stepper_ramp_t* ramp)
{
    if (ramp == NULL)
        return false;

    stepper_ramp_t next = *ramp;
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
            if (next.step_count >= next.decel_start) {
                next.accel_count = next.decel_val;
                next.remainder = 0;
                next.state =  DECEL;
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


bool STEPPER_SetDirections(const stepper_move_t* move, uint8_t step_direction_invert)
{
    if (move == NULL)
        return false;

    uint8_t axes = 0U;

    for (uint16_t i = 0U; i < AXIS_COUNT; i++) {
        if (move->direction[i] != 1 && move->direction[i] != -1)
            return false;

        if (move->direction[i] < 0)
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



