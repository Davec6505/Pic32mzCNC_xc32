#include "gcode_parser.h"
#include "motion/planner.h"
#include "motion/stepper.h"
#include "motion/kinematics.h"
#include "tmr_common.h"
#include "settings_nvm_mock.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

CNC_RuntimeState cnc_runtime;
uint32_t LATDSET, LATDCLR, LATFSET, LATFCLR, LATGSET, LATGCLR;
uint32_t LATBSET, LATBCLR, LATCSET, LATCCLR;
static uint8_t input[1024];
static size_t input_head, input_tail;
static char output[8192];
static size_t output_length;
static uint32_t tmr23_stop_count;

uint32_t TMR23_FrequencyGet(void) { return 6250000U; }
void TMR23_Stop(void) { tmr23_stop_count++; }
void TMR23_Start(void) {}
bool TMR23_IsRunning(void) { return false; }
bool TMR23_PeriodSet(uint32_t period) { (void)period; return true; }
uint32_t TMR23_CounterGet(void) { return 0U; }
void TMR23_CallbackRegister(TMR_CALLBACK callback, uintptr_t context)
{ (void)callback; (void)context; }
void TMR4_Start(void) {}
void TMR4_Stop(void) {}
bool TMR4_IsRunning(void) { return false; }
void TMR4_PeriodSet(uint16_t period) { (void)period; }
uint16_t TMR4_CounterGet(void) { return 0U; }
void TMR4_CallbackRegister(TMR_CALLBACK callback, uintptr_t context)
{ (void)callback; (void)context; }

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

static void feed(const char* line)
{
    while (*line != '\0') {
        char ch = *line++;
        if (ch == CMD_STATUS_REPORT) CNC_ExecuteSet(EXEC_STATUS_REPORT);
        else {
            assert(input_head < sizeof(input));
            input[input_head++] = (uint8_t)ch;
        }
    }
}

static void service(unsigned int count)
{
    while (count-- != 0U) {
        GCODE_Tasks(100000.0);
        GCODE_ServiceMotion();
    }
}

static void clear_output(void)
{
    output_length = 0U;
    output[0] = '\0';
}

int main(void)
{
    /* The coordinator must request a stepper stop. */
    tmr23_stop_count = 0U;
    GCODE_StopMotion();
    assert(tmr23_stop_count == 1U);
    NVM_MockReset();
    GCODE_Initialize();
    assert(GCODE_SynchronizePlanner());
    service(10U);
    assert(strcmp(output, GRBL_BANNER) == 0);
    clear_output();

    /* A mode-only line is accepted without moving anything. */
    feed("G90\n");
    service(100U);
    assert(strcmp(output, GRBL_OK) == 0);
    assert(cnc_runtime.state == STATE_IDLE);
    assert(planner_buffer_count() == 0U);

    /* Check mode validates motion lines but never moves or queues them. */
    clear_output();
    feed("$C\nG1 X20 F600\n");
    service(200U);
    assert(strcmp(output, GRBL_MSG_CHECK_ENABLED GRBL_OK) == 0);
    assert(cnc_runtime.state == STATE_CHECK_MODE);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);
    assert(planner_buffer_count() == 0U);

    /* Exercise the real parser, planner, and segment producer without motion. */
    NVM_MockReset();
    GCODE_Initialize();
    assert(GCODE_SynchronizePlanner());
    clear_output();
    for (unsigned int i = 0U; i < 10U; i++) {
        GCODE_Tasks(100000.0);
        assert(GCODE_ServicePendingMotion());
    }
    assert(strcmp(output, GRBL_BANNER) == 0);
    clear_output();
    feed("G1 X1 Y0.5 F600\n");
    for (unsigned int i = 0U; i < 100U; i++) {
        GCODE_Tasks(100000.0);
        assert(GCODE_ServicePendingMotion());
    }
    assert(strcmp(output, GRBL_OK) == 0);
    assert(planner_buffer_count() == 1U);

    motion_plan_segment_t plan;
    assert(planner_buffer_claim(&plan));
    assert(planner_buffer_count() == 1U);
    assert(plan.cruise.entry_step_rate == 0.0);
    assert(plan.cruise.exit_step_rate == 0.0);
    const E_AXIS axis[AXIS_COUNT] = {AXIS_X, AXIS_Y, AXIS_Z, AXIS_A};
    stepper_move_t producer;
    assert(STEPPER_PrepareMove(axis, plan.cruise.axis_steps,
                               plan.cruise.nominal_step_rate,
                               plan.cruise.max_acceleration_steps_per_s2,
                               TMR23_FrequencyGet(), &producer));
    uint32_t remaining_delay = (uint32_t)producer.ramp.step_delay;
    segment_buffer_t buffer;
    assert(segment_buffer_init(&buffer));
    uint32_t total_steps = 0U;
    uint32_t axis_steps[AXIS_COUNT] = {0};
    stepper_interpolation_t interpolation = producer.interpolation;
    while (remaining_delay != 0U) {
        assert(STEPPER_ServiceSegments(&buffer, &producer, &remaining_delay));
        const step_segment_t* segment;
        assert(segment_buffer_peek(&buffer, &segment));
        assert(segment->duration_ticks > 0U && segment->duration_ticks <= 62500U);
        assert(segment->interpolation.completed == interpolation.completed);
        stepper_segment_cursor_t cursor;
        assert(STEPPER_QueueSegmentBegin(&buffer, &cursor) == STEPPER_QUEUE_READY);
        assert(cursor.segment == segment);
        uint32_t replay_steps = 0U;
        uint32_t replay_ticks = 0U;
        for (;;) {
            uint32_t ticks;
            uint8_t axes;
            stepper_segment_result_t result = STEPPER_SegmentNext(&cursor, &ticks, &axes);
            if (result == STEPPER_SEGMENT_COMPLETE)
                break;
            assert(result == STEPPER_SEGMENT_STEP || result == STEPPER_SEGMENT_WAIT);
            replay_ticks += ticks;
            if (result == STEPPER_SEGMENT_WAIT) {
                assert(axes == 0U);
                continue;
            }
            uint8_t expected_axes;
            assert(STEPPER_InterpolationNext(&interpolation, &expected_axes) ==
                   STEPPER_INTERPOLATION_STEP);
            assert(axes == expected_axes);
            for (unsigned int j = 0U; j < AXIS_COUNT; j++) {
                if (bit_istrue(axes, bit(j)))
                    axis_steps[j]++;
            }
            replay_steps++;
        }
        assert(replay_steps == segment->total_steps);
        assert(replay_ticks == segment->duration_ticks);
        total_steps += segment->total_steps;
        assert(segment_buffer_dequeue(&buffer));
    }
    assert(total_steps == 80U);
    assert(axis_steps[AXIS_X] == 80U && axis_steps[AXIS_Y] == 40U);
    assert(producer.interpolation.completed == 80U);
    assert(planner_buffer_dequeue(&plan));
    assert(planner_buffer_count() == 0U);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);
    assert(cnc_runtime.position_steps[AXIS_Y] == 0);

    /* Look-ahead boundary speeds must produce feasible kinematic profiles. */
    clear_output();
    feed("G1 X2 Y0.5\nG1 X3 Y0.5\nG1 X4 Y0.5\nG1 Z1\n");
    for (unsigned int i = 0U; i < 400U; i++) {
        GCODE_Tasks(100000.0);
        assert(GCODE_ServicePendingMotion());
    }
    assert(strcmp(output, GRBL_OK GRBL_OK GRBL_OK GRBL_OK) == 0);
    assert(planner_buffer_count() == 4U);
    double previous_exit = 0.0;
    double previous_step_exit = 0.0;
    for (unsigned int i = 0U; i < 4U; i++) {
        kinematics_profile_t profile;
        assert(planner_buffer_claim(&plan));
        assert(plan.cruise.entry_speed == previous_exit);
        assert(fabs(plan.cruise.entry_step_rate -
                    plan.cruise.entry_speed * plan.cruise.total_steps /
                    plan.cruise.path_length) < 0.000001);
        if (i == 3U)
            assert(plan.cruise.entry_step_rate > previous_step_exit);
        assert(KINEMATICS_CalculateProfile(
            plan.cruise.total_steps, plan.cruise.nominal_step_rate,
            plan.cruise.entry_step_rate, plan.cruise.exit_step_rate,
            plan.cruise.max_acceleration_steps_per_s2, &profile));
        assert(profile.peak_step_rate <= plan.cruise.nominal_step_rate);
        assert(fabs(profile.accel_steps + profile.cruise_steps + profile.decel_steps -
                    (double)plan.cruise.total_steps) < 0.000001);
        {
            if (i == 0U)
                assert(plan.cruise.entry_step_rate == 0.0);
            else if (i == 1U)
                assert(plan.cruise.entry_step_rate == plan.cruise.nominal_step_rate);
            if (i <= 1U)
                assert(plan.cruise.exit_step_rate == plan.cruise.nominal_step_rate);
            assert(STEPPER_PrepareMoveWithBoundaryRates(
                axis, plan.cruise.axis_steps, plan.cruise.nominal_step_rate,
                plan.cruise.entry_step_rate, plan.cruise.exit_step_rate,
                plan.cruise.max_acceleration_steps_per_s2, TMR23_FrequencyGet(),
                &producer));
            remaining_delay = (uint32_t)producer.ramp.step_delay;
            assert(segment_buffer_init(&buffer));
            uint32_t produced_steps = 0U;
            uint64_t produced_ticks = 0U;
            uint64_t last_step_tick = 0U;
            while (remaining_delay != 0U) {
                assert(STEPPER_ServiceSegments(&buffer, &producer, &remaining_delay));
                const step_segment_t* segment;
                assert(segment_buffer_peek(&buffer, &segment));
                stepper_segment_cursor_t cursor;
                assert(STEPPER_QueueSegmentBegin(&buffer, &cursor) == STEPPER_QUEUE_READY);
                uint64_t event_tick = produced_ticks;
                for (;;) {
                    uint32_t ticks;
                    uint8_t axes;
                    stepper_segment_result_t result =
                        STEPPER_SegmentNext(&cursor, &ticks, &axes);
                    if (result == STEPPER_SEGMENT_COMPLETE)
                        break;
                    assert(result == STEPPER_SEGMENT_STEP || result == STEPPER_SEGMENT_WAIT);
                    event_tick += ticks;
                    if (result == STEPPER_SEGMENT_WAIT) {
                        assert(axes == 0U);
                        continue;
                    }
                    double entry = plan.cruise.entry_step_rate;
                    double exit = plan.cruise.exit_step_rate;
                    double accel = plan.cruise.max_acceleration_steps_per_s2;
                    double position = produced_steps;
                    double end_position = position + 1.0;
                    double duration = 0.0;
                    double phase_end = fmin(end_position, profile.accel_steps);
                    if (position < phase_end) {
                        double start = sqrt(entry * entry + 2.0 * accel * position);
                        double end = sqrt(entry * entry + 2.0 * accel * phase_end);
                        duration += 2.0 * (phase_end - position) / (start + end);
                        position = phase_end;
                    }
                    double decel_start = plan.cruise.total_steps - profile.decel_steps;
                    phase_end = fmin(end_position, decel_start);
                    if (position < phase_end) {
                        duration += (phase_end - position) / profile.peak_step_rate;
                        position = phase_end;
                    }
                    if (position < end_position) {
                        double start = sqrt(exit * exit +
                            2.0 * accel * (plan.cruise.total_steps - position));
                        double end = sqrt(exit * exit +
                            2.0 * accel * (plan.cruise.total_steps - end_position));
                        duration += 2.0 * (end_position - position) / (start + end);
                    }
                    double interval = TMR23_FrequencyGet() * duration;
                    assert(fabs((double)(event_tick - last_step_tick) - interval) <=
                           fmax(1.0, interval * 0.01));
                    last_step_tick = event_tick;
                    produced_steps++;
                }
                assert(event_tick == produced_ticks + segment->duration_ticks);
                produced_ticks += segment->duration_ticks;
                assert(segment_buffer_dequeue(&buffer));
            }
            assert(produced_steps == plan.cruise.total_steps);
            assert(last_step_tick == produced_ticks);
            if (i == 1U)
                assert(produced_ticks == (uint64_t)produced_steps *
                                         (uint32_t)ceil(TMR23_FrequencyGet() /
                                                        plan.cruise.nominal_step_rate));
        }
        previous_exit = plan.cruise.exit_speed;
        previous_step_exit = plan.cruise.exit_step_rate;
    }
    assert(previous_exit == 0.0);
    assert(cnc_runtime.position_steps[AXIS_X] == 0);
    assert(cnc_runtime.position_steps[AXIS_Y] == 0);

    puts("Direct motion tests passed");
    return 0;
}
