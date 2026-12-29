#include "stepper.h"
#include "kinematics.h"

#include <math.h>
#include "pins.h"
#include "tmr23.h"
#include "tmr4.h"

stepper_move_t stepper_move;


static void STEPPER_Timer3Callback(uint32_t status, uintptr_t context){
stepper_move_t* move = (stepper_move_t*)context;
uint8_t axes = 0U;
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
               // Handle step
                if (bit_istrue(axes, bit(AXIS_X))) StepX_Set();
                if (bit_istrue(axes, bit(AXIS_Y))) StepY_Set();
                if (bit_istrue(axes, bit(AXIS_Z))) StepZ_Set();
                if (bit_istrue(axes, bit(AXIS_A))) StepA_Set();
                TMR4_Start();  
                  move->ramp.step_count++;        
               break;
       }

  
}

static void STEPPER_Timer4Callback(uint32_t status, uintptr_t context){
    TMR4_Stop();
    StepX_Clear();
    StepY_Clear();
    StepZ_Clear();
    StepA_Clear();
}

void STEPPER_Initialize(void){
    TMR23_CallbackRegister(STEPPER_Timer3Callback, (uintptr_t)&stepper_move);
    TMR4_CallbackRegister(STEPPER_Timer4Callback, 0);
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

bool STEPPER_InterpolationInitialize(stepper_interpolation_t* interpolation, const E_AXIS axis[AXIS_COUNT],const uint32_t steps[AXIS_COUNT])
{
    if (interpolation == NULL || axis == NULL || steps == NULL)
        return false;
    
    stepper_interpolation_t next;
    next.master_steps = 0U;
    
    for (unsigned int i = 0U; i < AXIS_COUNT; i++) {
        if ((unsigned int)axis[i] >= AXIS_COUNT)
            return false;
    
        for (unsigned int j = 0U; j < i; j++) {
            if (axis[i] == axis[j])
                return false;
        }
    
        if (steps[i] > next.master_steps) {
            next.master_steps = steps[i];
            next.master_axis = axis[i];
        }
    }
    
    if (next.master_steps == 0U)
        return false;

    next.completed = 0U;

    unsigned int j = 0U;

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



bool STEPPER_AdvanceRamp(stepper_ramp_t* ramp)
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
        case  DECEL:
            if (!STEPPER_CalculateDelay(&next))
                return false;
            if (next.accel_count >= -1)
                next.state =  STOP;
            break;
        default:
            return false;
    }

    *ramp = next;
    return true;
}



stepper_interpolation_result_t STEPPER_InterpolationNext( stepper_interpolation_t* interpolation, uint8_t* axes)
{
    if (interpolation == NULL || axes == NULL ||
        (unsigned int)interpolation->master_axis >= AXIS_COUNT ||
        interpolation->master_steps == 0U ||
        interpolation->completed > interpolation->master_steps)
        return STEPPER_INTERPOLATION_ERROR;

    for (unsigned int i = 0; i < AXIS_COUNT - 1U; i++) {
        if ((unsigned int)interpolation->follower_axis[i] >= AXIS_COUNT ||
            interpolation->master_axis == interpolation->follower_axis[i] ||
            interpolation->follower_steps[i] > interpolation->master_steps ||
            interpolation->error[i] < -2 * (int64_t)interpolation->master_steps ||
            interpolation->error[i] >= 2 * (int64_t)interpolation->master_steps)
            return STEPPER_INTERPOLATION_ERROR;

        for (unsigned int j = 0; j < i; j++) {
            if (interpolation->follower_axis[i] == interpolation->follower_axis[j])
                return STEPPER_INTERPOLATION_ERROR;
        }
    }

    if (interpolation->completed == interpolation->master_steps)
        return STEPPER_INTERPOLATION_COMPLETE;

    uint8_t next_axes = (uint8_t)bit(interpolation->master_axis);
    for (unsigned int i = 0; i < AXIS_COUNT - 1U; i++) {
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



