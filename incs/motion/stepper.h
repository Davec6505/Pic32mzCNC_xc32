#ifndef STEPPER_H
#define STEPPER_H

#include "globals.h"

typedef enum {
    STOP,
    ACCEL,
    RUN,
    DECEL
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
    E_AXIS follower_axis[AXIS_COUNT -1];
    uint32_t master_steps;
    uint32_t follower_steps[AXIS_COUNT - 1];
    uint32_t completed;
    int64_t error[AXIS_COUNT - 1];
} stepper_interpolation_t;

typedef struct stepper_move {
    stepper_interpolation_t interpolation;
    stepper_ramp_t ramp;
    int8_t direction[AXIS_COUNT];
} stepper_move_t ;

typedef enum {
    STEPPER_INTERPOLATION_ERROR,
    STEPPER_INTERPOLATION_COMPLETE,
    STEPPER_INTERPOLATION_STEP
} stepper_interpolation_result_t;

bool  STEPPER_AdvanceRamp(stepper_ramp_t* ramp);


/** register the callbacks and any other declerations */
void STEPPER_Initialize(void);

/** Prepare four-axis Bresenham interpolation. */
bool STEPPER_InterpolationInitialize(stepper_interpolation_t* interpolation, const E_AXIS axis[AXIS_COUNT],const uint32_t steps[AXIS_COUNT]);

/** Return the axes to pulse for the next master step. */
stepper_interpolation_result_t STEPPER_InterpolationNext(stepper_interpolation_t* interpolation, uint8_t* axes);

/** Prepare a stepper move with the specified axis steps, step rate, acceleration, and timer frequency. */
bool STEPPER_PrepareMove(const E_AXIS axis[AXIS_COUNT], const int32_t axis_steps[AXIS_COUNT], double step_rate, double acceleration, uint32_t timer_frequency, stepper_move_t* move);

/** Set the stepper motor directions based on the specified move and step direction invert mask. */
bool STEPPER_SetDirections(const stepper_move_t* move, uint8_t step_direction_invert);

/** Start the prepared stepper move. Returns true if the move was successfully started. */
bool STEPPER_StartMove(void);


#endif // STEPPER_H