#ifndef STEPPER_H
#define STEPPER_H

#include "globals.h"

typedef enum {
    STEPPER_RAMP_STOP,
    STEPPER_RAMP_ACCEL,
    STEPPER_RAMP_RUN,
    STEPPER_RAMP_DECEL
} stepper_ramp_state_t;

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
} stepper_ramp_t;

typedef struct {
    E_AXIS master_axis;
    E_AXIS follower_axis;
    uint32_t master_steps;
    uint32_t follower_steps;
    uint32_t completed;
    int64_t error;
} stepper_interpolation_t;

typedef enum {
    STEPPER_INTERPOLATION_ERROR,
    STEPPER_INTERPOLATION_COMPLETE,
    STEPPER_INTERPOLATION_STEP
} stepper_interpolation_result_t;

bool STEPPER_AdvanceRamp(stepper_ramp_t* ramp);

/** Prepare one AVR446 ramp using steps/s and steps/s².
 * The output remains unchanged if the move or timer interval is invalid.
 */
bool STEPPER_PrepareRamp(uint32_t steps, double step_rate,
                         double acceleration, uint32_t timer_frequency,
                         stepper_ramp_t* ramp);

/** Prepare the original two-axis Bresenham interpolation. */
bool STEPPER_InterpolationInitialize(stepper_interpolation_t* interpolation,
                                     E_AXIS axis_a, uint32_t steps_a,
                                     E_AXIS axis_b, uint32_t steps_b);

/** Return the axes to pulse for the next master step. */
stepper_interpolation_result_t STEPPER_InterpolationNext(
    stepper_interpolation_t* interpolation, uint8_t* axes);

typedef enum {
    STEPPER_START_OK,
    STEPPER_START_NO_MOTION,
    STEPPER_START_BUSY,
    STEPPER_START_INVALID
} stepper_start_result_t;

/** Start a direct one- or two-axis move without the planner queue. */
stepper_start_result_t STEPPER_StartDirect(const int32_t axis_steps[AXIS_COUNT],
                                          double step_rate, double acceleration,
                                          uint16_t pulse_ticks,
                                          uint8_t direction_invert,
                                          bool enable_invert,
                                          uint32_t idle_delay_ms);
void STEPPER_InterruptHandler(E_AXIS axis);
void STEPPER_RequestHold(void);
bool STEPPER_Resume(void);
bool STEPPER_Abort(void);
bool STEPPER_TakeFault(void);
void STEPPER_ServiceIdle(void);

#endif // STEPPER_H