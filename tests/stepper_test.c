#include "stepper.h"
#include "kinematics.h"
#include "peripheral/ocr.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

CNC_RuntimeState cnc_runtime;
clk global_clk;
uint32_t IEC0SET, IEC1SET, IEC0CLR, IEC1CLR, IFS0, IFS1, IFS0CLR, IFS1CLR;
test_ipc3 IPC3bits;
test_ipc4 IPC4bits;
test_ipc6 IPC6bits;
test_ipc8 IPC8bits;
uint32_t OC2CON, OC3CON, OC5CON, OC6CON, OC7CON, OC8CON;
uint32_t T2CON, T3CON, T4CON, T5CON, T6CON, T7CON;
uint32_t TMR2, TMR3, TMR4, TMR5, TMR6, TMR7;
uint32_t PR2, PR3, PR4, PR5, PR6, PR7;
uint32_t T2CONSET, T2CONCLR, T4CONSET, T4CONCLR;
uint32_t T5CONSET, T5CONCLR, T6CONSET, T6CONCLR;
uint32_t OC2R, OC2RS, OC3R, OC3RS, OC5R, OC5RS, OC7R, OC7RS;
uint32_t LATASET, LATACLR, LATESET, LATECLR, LATGSET, LATGCLR;

static void finish_step(E_AXIS axis)
{
    switch (axis) {
        case AXIS_X: TMR2 = OC5RS; break;
        case AXIS_Y: TMR4 = OC2RS; break;
        case AXIS_Z: TMR6 = OC7RS; break;
        case AXIS_A: TMR5 = OC3RS; break;
        default: assert(false);
    }
    IFS0 = _IFS0_OC2IF_MASK | _IFS0_OC3IF_MASK | _IFS0_OC5IF_MASK;
    IFS1 = _IFS1_OC7IF_MASK;
    STEPPER_InterruptHandler(axis);
}

int main(void)
{
    OCR_Initialize();
    int32_t direct_steps[AXIS_COUNT] = {1000, -500, 0, 0};
    assert(STEPPER_StartDirect(direct_steps, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_OK);
    assert(cnc_runtime.state == STATE_CYCLE);
    assert(OC5CON == (_OC5CON_ON_MASK | _OC5CON_OCM2_MASK | _OC5CON_OCM0_MASK));
    assert(STEPPER_StartDirect(direct_steps, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_BUSY);
    uint32_t master_rise = OC5R;
    uint32_t master_fall = OC5RS;
    uint32_t initial_period = PR2;
    T2CONSET = T2CONCLR = 0U;
    finish_step(AXIS_X);
    assert(T2CONSET == 0U && T2CONCLR == 0U);
    assert(OC5R == master_rise && OC5RS == master_fall);
    assert(PR2 < initial_period);
    for (unsigned int i = 1; i < 100U; i++)
        finish_step(AXIS_X);
    assert(cnc_runtime.position_steps[AXIS_X] == 100);
    assert(cnc_runtime.position_steps[AXIS_Y] == -50);
    STEPPER_RequestHold();
    for (unsigned int i = 0; i < 100U && cnc_runtime.state == STATE_CYCLE; i++)
        finish_step(AXIS_X);
    assert(cnc_runtime.state == STATE_HOLD);
    assert(cnc_runtime.position_steps[AXIS_X] > 100);
    assert(cnc_runtime.position_steps[AXIS_X] < 1000);
    assert(STEPPER_Resume());
    for (unsigned int i = 0; i < 1000U && cnc_runtime.state == STATE_CYCLE; i++)
        finish_step(AXIS_X);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(cnc_runtime.position_steps[AXIS_X] == 1000);
    assert(cnc_runtime.position_steps[AXIS_Y] == -500);
    assert(!STEPPER_TakeFault());

    int32_t invalid_steps[AXIS_COUNT] = {1, 1, 1, 0};
    assert(STEPPER_StartDirect(invalid_steps, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_INVALID);
    int32_t too_fast[AXIS_COUNT] = {1, 0, 0, 0};
    assert(STEPPER_StartDirect(too_fast, OCR_TIMER_FREQUENCY / 20.0, 16000.0,
                               8U, 0U, false, 25U) == STEPPER_START_INVALID);
    assert(cnc_runtime.state == STATE_IDLE && !STEPPER_TakeFault());
    int32_t single_step[AXIS_COUNT] = {0, 0, -1, 0};
    assert(STEPPER_StartDirect(single_step, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_OK);
    finish_step(AXIS_Z);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(cnc_runtime.position_steps[AXIS_Z] == -1);

    cnc_runtime.position_referenced = true;
    assert(STEPPER_StartDirect(direct_steps, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_OK);
    assert(STEPPER_Abort());
    assert(!cnc_runtime.position_referenced);
    cnc_runtime.state = STATE_IDLE;

    for (int32_t length = 1; length <= 120; length++) {
        cnc_runtime.position_steps[AXIS_X] = 0;
        int32_t hold_steps[AXIS_COUNT] = {length, 0, 0, 0};
        assert(STEPPER_StartDirect(hold_steps, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
               STEPPER_START_OK);
        STEPPER_RequestHold();
        for (int32_t i = 0; i <= length && cnc_runtime.state == STATE_CYCLE; i++)
            finish_step(AXIS_X);
        assert(cnc_runtime.state == STATE_IDLE || cnc_runtime.state == STATE_HOLD);
        if (cnc_runtime.state == STATE_HOLD) {
            assert(STEPPER_Resume());
            for (int32_t i = 0; i <= length && cnc_runtime.state == STATE_CYCLE; i++)
                finish_step(AXIS_X);
        }
        assert(cnc_runtime.state == STATE_IDLE);
        assert(cnc_runtime.position_steps[AXIS_X] == length);
        assert(!STEPPER_TakeFault());
    }

    (void)STEPPER_Abort();
    int32_t x_step[AXIS_COUNT] = {1, 0, 0, 0};
    int32_t z_step[AXIS_COUNT] = {0, 0, 1, 0};
    global_clk.millis = UINT32_MAX - 2U;
    assert(STEPPER_StartDirect(x_step, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_OK);
    finish_step(AXIS_X);
    assert(STEPPER_StartDirect(z_step, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_OK);
    finish_step(AXIS_Z);
    LATGSET = 0U;
    LATESET = 0U;
    global_clk.millis += 3U;
    STEPPER_ServiceIdle();
    assert(LATGSET == 0U && LATESET == 0U);
    global_clk.millis++;
    STEPPER_ServiceIdle();
    assert(LATGSET == _LATG_LATG14_MASK);
    assert(LATESET == _LATE_LATE4_MASK);

    LATGSET = 0U;
    assert(STEPPER_StartDirect(x_step, 1000.0, 16000.0, 8U, 0U, false, 0U) ==
           STEPPER_START_OK);
    finish_step(AXIS_X);
    assert(LATGSET == _LATG_LATG14_MASK);

    LATGCLR = 0U;
    assert(STEPPER_StartDirect(x_step, 1000.0, 16000.0, 8U, 0U, true, 255U) ==
           STEPPER_START_OK);
    finish_step(AXIS_X);
    LATGCLR = 0U;
    global_clk.millis += 100U;
    STEPPER_ServiceIdle();
    assert(LATGCLR == 0U);
    (void)STEPPER_Abort();
    assert(LATGCLR == _LATG_LATG14_MASK);

    int32_t paired_steps[AXIS_COUNT] = {3, 3, 0, 0};
    cnc_runtime.position_referenced = true;
    assert(STEPPER_StartDirect(paired_steps, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_OK);
    TMR2 = OC5RS;
    IFS0 = 0U;
    STEPPER_InterruptHandler(AXIS_X);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!cnc_runtime.position_referenced);
    assert(STEPPER_TakeFault());
    cnc_runtime.state = STATE_IDLE;

    int32_t late_steps[AXIS_COUNT] = {3, 0, 0, 0};
    cnc_runtime.position_referenced = true;
    assert(STEPPER_StartDirect(late_steps, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_OK);
    TMR2 = OC5R;
    STEPPER_InterruptHandler(AXIS_X);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!cnc_runtime.position_referenced);
    assert(STEPPER_TakeFault());
    cnc_runtime.state = STATE_IDLE;

    cnc_runtime.position_referenced = true;
    assert(STEPPER_StartDirect(x_step, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_OK);
    TMR2 = OC5R;
    STEPPER_InterruptHandler(AXIS_X);
    assert(cnc_runtime.state == STATE_ALARM);
    assert(!cnc_runtime.position_referenced);
    assert(STEPPER_TakeFault());
    cnc_runtime.state = STATE_IDLE;

    int32_t switched_steps[AXIS_COUNT] = {1, 2, 0, 0};
    assert(STEPPER_StartDirect(switched_steps, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_OK);
    finish_step(AXIS_Y);
    assert(PR2 == UINT16_MAX);
    finish_step(AXIS_Y);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(!STEPPER_TakeFault());
    int32_t a_step[AXIS_COUNT] = {0, 0, 0, 1};
    assert(STEPPER_StartDirect(a_step, 1000.0, 16000.0, 8U, 0U, false, 25U) ==
           STEPPER_START_OK);
    assert(OC3CON == (_OC3CON_ON_MASK | _OC3CON_OCM2_MASK |
                      _OC3CON_OCM0_MASK | _OC3CON_OCTSEL_MASK));
    finish_step(AXIS_A);
    assert(cnc_runtime.state == STATE_IDLE);

    stepper_interpolation_t interpolation;
    uint8_t axes = 0U;
    assert(STEPPER_InterpolationInitialize(&interpolation, AXIS_X, 10U, AXIS_Y, 5U));
    unsigned int x_steps = 0U, y_steps = 0U;
    for (unsigned int i = 0; i < 10U; i++) {
        assert(STEPPER_InterpolationNext(&interpolation, &axes) ==
               STEPPER_INTERPOLATION_STEP);
        if (bit_istrue(axes, bit(AXIS_X))) x_steps++;
        if (bit_istrue(axes, bit(AXIS_Y))) y_steps++;
    }
    assert(x_steps == 10U && y_steps == 5U);
    axes = 0U;
    assert(STEPPER_InterpolationNext(&interpolation, &axes) ==
           STEPPER_INTERPOLATION_COMPLETE);
    assert(axes == 0U);

    assert(STEPPER_InterpolationInitialize(&interpolation, AXIS_Z, 0U, AXIS_A, 3U));
    for (unsigned int i = 0; i < 3U; i++) {
        assert(STEPPER_InterpolationNext(&interpolation, &axes) ==
               STEPPER_INTERPOLATION_STEP);
        assert(axes == bit(AXIS_A));
    }
    assert(!STEPPER_InterpolationInitialize(&interpolation, AXIS_X, 0U, AXIS_Y, 0U));
    assert(!STEPPER_InterpolationInitialize(&interpolation, AXIS_X, 1U, AXIS_X, 1U));
    assert(STEPPER_InterpolationNext(NULL, &axes) == STEPPER_INTERPOLATION_ERROR);
    interpolation.error = INT64_MAX;
    assert(STEPPER_InterpolationNext(&interpolation, &axes) == STEPPER_INTERPOLATION_ERROR);

    for (uint32_t a = 0U; a <= 12U; a++) {
        for (uint32_t b = 0U; b <= 12U; b++) {
            if (a == 0U && b == 0U) continue;
            assert(STEPPER_InterpolationInitialize(&interpolation, AXIS_X, a, AXIS_A, b));
            uint32_t count_a = 0U, count_b = 0U;
            while (STEPPER_InterpolationNext(&interpolation, &axes) ==
                   STEPPER_INTERPOLATION_STEP) {
                if (bit_istrue(axes, bit(AXIS_X))) count_a++;
                if (bit_istrue(axes, bit(AXIS_A))) count_b++;
            }
            assert(count_a == a && count_b == b);
        }
    }

    uint16_t initial_delay = 0;
    assert(KINEMATICS_CalculateInitialDelay(781250U, 16000.0, &initial_delay));
    assert(initial_delay == 5905U);
    initial_delay = 123U;
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 1.0, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 0.0, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, NAN, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(0U, 16000.0, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 16000.0, NULL));
    assert(initial_delay == 123U);

    stepper_ramp_t prepared = {0};
    assert(STEPPER_PrepareRamp(100U, 1000.0, 16000.0, 781250U, &prepared));
    assert(prepared.step_delay == 5905);
    assert(prepared.min_delay == 782);
    assert(prepared.decel_start == 69U);
    assert(prepared.decel_val == -31);
    assert(prepared.state == STEPPER_RAMP_ACCEL);
    stepper_ramp_t unchanged = prepared;
    assert(!STEPPER_PrepareRamp(0U, 1000.0, 16000.0, 781250U, &prepared));
    assert(!STEPPER_PrepareRamp(100U, 1.0, 16000.0, 781250U, &prepared));
    assert(!STEPPER_PrepareRamp(100U, 1000.0, 0.0, 781250U, &prepared));
    assert(!STEPPER_PrepareRamp(100U, NAN, 16000.0, 781250U, &prepared));
    assert(prepared.step_delay == unchanged.step_delay);
    assert(prepared.decel_start == unchanged.decel_start);

    for (uint32_t count = 1U; count <= 200U; count++) {
        assert(STEPPER_PrepareRamp(count, 1000.0, 16000.0, 781250U, &prepared));
        for (uint32_t step = 1U; step < count; step++) {
            prepared.step_count = step;
            assert(STEPPER_AdvanceRamp(&prepared));
            assert(prepared.step_delay >= prepared.min_delay);
            assert(prepared.step_delay <= UINT16_MAX);
            if (prepared.state == STEPPER_RAMP_STOP)
                assert(step == count - 1U);
        }
    }

    stepper_ramp_t ramp = {
        .state = STEPPER_RAMP_ACCEL,
        .step_delay = 1000,
        .min_delay = 500,
        .accel_count = 1,
        .step_count = 1,
        .max_step_limit = 2,
        .decel_start = 5,
        .decel_val = -3
    };

    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.step_delay == 778);
    assert(ramp.accel_count == 2);
    assert(ramp.remainder == 2);
    assert(ramp.state == STEPPER_RAMP_ACCEL);

    ramp.step_count = 3;
    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.state == STEPPER_RAMP_RUN);

    ramp.step_count = 5;
    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.step_delay == 500);
    assert(ramp.state == STEPPER_RAMP_DECEL);
    assert(ramp.accel_count == -3);
    assert(ramp.remainder == 0);

    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.step_delay == 642);
    assert(ramp.state == STEPPER_RAMP_DECEL);
    assert(STEPPER_AdvanceRamp(&ramp));
    assert(ramp.state == STEPPER_RAMP_STOP);

    ramp.state = STEPPER_RAMP_ACCEL;
    ramp.accel_count = INT32_MAX;
    ramp.step_delay = 1000;
    assert(!STEPPER_AdvanceRamp(&ramp));
    assert(ramp.accel_count == INT32_MAX);
    assert(ramp.step_delay == 1000);
    assert(!STEPPER_AdvanceRamp(NULL));

    puts("Stepper ramp tests passed");
    return 0;
}
