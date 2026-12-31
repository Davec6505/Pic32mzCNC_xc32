#include "stepper.h"
#include "kinematics.h"
#include "tmr_common.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

static TMR_CALLBACK tmr23_callback;
static uintptr_t tmr23_context;
static TMR_CALLBACK tmr4_callback;
static uintptr_t tmr4_context;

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

uint32_t LATDSET, LATDCLR, LATFSET, LATFCLR, LATGSET, LATGCLR;
uint32_t LATBSET, LATBCLR, LATCSET, LATCCLR;
CNC_RuntimeState cnc_runtime;
static uint32_t tmr23_period;
static uint32_t tmr23_stop_count;
static uint32_t tmr4_start_count;
static uint32_t tmr4_stop_count;

void TMR23_PeriodSet(uint32_t period)
{
    tmr23_period = period;
}

void TMR23_Stop(void)
{
    tmr23_stop_count++;
}

void TMR4_Start(void)
{
    tmr4_start_count++;
}

void TMR4_Stop(void)
{
    tmr4_stop_count++;
}

bool TMR4_IsRunning(void)
{
    return tmr4_start_count != tmr4_stop_count;
}

int main(void)
{
    const E_AXIS axis[AXIS_COUNT] = {AXIS_X, AXIS_Y, AXIS_Z, AXIS_A};
    const int32_t axis_steps[AXIS_COUNT] = {10, -5, 3, 0};

    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    assert(stepper_move.direction[AXIS_X] == 1);
    assert(stepper_move.direction[AXIS_Y] == -1);
    assert(stepper_move.direction[AXIS_Z] == 1);

    STEPPER_Initialize();
    assert(tmr23_callback != NULL);
    assert(tmr4_callback != NULL);

    for (uint16_t i = 0U; i < 10U; i++) {
        if (i == 9U)
            LATDCLR = LATFCLR = 0U;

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

    assert(!STEPPER_PrepareMove(NULL, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    assert(!STEPPER_PrepareMove(axis, axis_steps, 0.0, 10000.0,
                                6250000U, &stepper_move));

    assert(!STEPPER_PrepareMove(
        (const E_AXIS[AXIS_COUNT]){AXIS_X, AXIS_X, AXIS_Z, AXIS_A},
        axis_steps, 1000.0, 10000.0, 6250000U, &stepper_move));

    assert(stepper_move.interpolation.completed == 10U);
    assert(stepper_move.direction[AXIS_Y] == -1);

    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    for (uint16_t i = 1U; i <= 10U; i++) {
        stepper_move.ramp.step_count = i;
        assert(STEPPER_AdvanceRamp(&stepper_move.ramp));

        if (i < 10U)
            assert(stepper_move.ramp.state != STOP);
    }

    assert(stepper_move.ramp.state == STOP);

    assert(STEPPER_PrepareMove(
        axis, (const int32_t[AXIS_COUNT]){1, 0, 0, 0},
        1000.0, 10000.0, 6250000U, &stepper_move));

    stepper_move.ramp.step_count = 1U;
    assert(STEPPER_AdvanceRamp(&stepper_move.ramp));
    assert(stepper_move.ramp.state == STOP);

    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    const int32_t initial_delay = stepper_move.ramp.step_delay;

    stepper_move.ramp.step_count = 1U;
    assert(STEPPER_AdvanceRamp(&stepper_move.ramp));

    assert(stepper_move.ramp.step_delay ==
           initial_delay - (2 * initial_delay / 5));


    /** Test the ramp acceleration and deceleration behavior */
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

    /** Test the ramp behavior for a long move */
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


    /** Test setting the stepper motor directions */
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

    /**tmr23 period set test */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));

    tmr23_period = 0U;
    previous_delay = stepper_move.ramp.step_delay;

    tmr23_callback(0U, tmr23_context);

    assert(stepper_move.ramp.step_count == 1U);
    assert(stepper_move.ramp.step_delay < previous_delay);
    assert(tmr23_period == (uint32_t)stepper_move.ramp.step_delay - 1U);

    tmr4_callback(0U, tmr4_context);

    /**test handling of active step pulse when TMR4 is running */
    assert(STEPPER_PrepareMove(axis, axis_steps, 1000.0, 10000.0,
                                6250000U, &stepper_move));
    
    tmr23_stop_count = 0U;
    tmr4_start_count = 0U;
    tmr4_stop_count = 0U;
    cnc_runtime.position_steps[AXIS_X] = 0;
    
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


    puts("Stepper move test passed");
    return 0;
}
