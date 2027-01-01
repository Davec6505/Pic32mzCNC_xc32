#ifndef PLANNER_H
#define PLANNER_H

/**
 * @file planner.h
 * @brief Motion planner interface.
 */

 
 #include "globals.h"
#include "gcode/gcode_parser.h"

#define PLANNER_BUFFER_SIZE 64U
#define PLANNER_DEFER_KINEMATICS bit(0)





typedef struct {
    /* Move geometry */
    int32_t axis_steps[AXIS_COUNT];
    uint32_t total_steps;          
    
    /* Master step events */
    uint32_t cruise_steps;

    /* Master step rates, in steps per second. */
    double nominal_step_rate;
    double entry_step_rate;
    double exit_step_rate;

    /* Constraints needed for lookahead */
    uint32_t max_acceleration_steps_per_s2;

    /* Look-ahead values use path units and seconds. */
    double path_length;
    double unit_vector[AXIS_COUNT];
    double nominal_speed;
    double max_entry_speed;
    double entry_speed;
    double exit_speed;
    double acceleration;
    float axis_acceleration[AXIS_COUNT];
    float junction_deviation;
} motion_plan_t;

typedef enum {
    PLANNER_BLOCK_MOTION,
    PLANNER_BLOCK_ARC,
    PLANNER_BLOCK_COMMAND,
    PLANNER_BLOCK_DWELL,
    PLANNER_BLOCK_ACCESSORY,
    PLANNER_BLOCK_PROGRAM_FLOW
} planner_block_type_t;

typedef struct {
    planner_block_type_t type;
    /* Associated actions execute in accessory, dwell, motion, program-flow order. */
    uint8_t flags;
    uint8_t spindle;
    uint8_t coolant;
    uint8_t program_flow;
    uint32_t line_number;
    float dwell_seconds;
    float spindle_speed;
    gcode_motion_block command;
    motion_plan_t cruise;
} motion_plan_segment_t;


typedef struct {
    motion_plan_segment_t blocks[PLANNER_BUFFER_SIZE];
    float planned_position[AXIS_COUNT];
    double exit_speed; /* Committed boundary speed in path units per second. */
    uint8_t flags;
    volatile uint32_t read_index;
    uint32_t claim_index;
    volatile uint32_t write_index;
} planner_buffer_t;



/** Clear the stopped planner queue and set its X/Y/Z/A planned position.
 * Returns false for a null or non-finite position without changing the queue.
 */
bool planner_buffer_init(const float machine_position[AXIS_COUNT]);

/** Prepare and enqueue a G0/G1/G2/G3 block with its associated actions.
 * On PLANNER_RESULT_PLANNED, plan receives the grouped block. Actions execute
 * in accessory, dwell, motion, program-flow order. A zero-step move without actions returns
 * PLANNER_RESULT_NO_MOTION and still advances planned position.
 * A full queue or error leaves the queue and planned position unchanged.
 * Claimed blocks are not recalculated; later look-ahead is anchored to the
 * last claimed exit speed. This is not yet connected to an executing stepper.
 * Arcs and later commands are retained as uncalculated blocks until the queue
 * is reset; their kinematics and action execution are not implemented.
 * Nominal step rates are not yet checked against timer hardware limits.
 */
planner_result_t planner_create_plan(const gcode_motion_block* block,motion_plan_segment_t* plan);
/** Calculate signed X/Y/Z/A step differences and the master-step count.
 * Invalid moves and invalid inputs have distinct results; geometry is changed
 * only on PLANNER_GEOMETRY_OK.
 */
planner_geometry_result_t planner_calculate_geometry(const float start_position[AXIS_COUNT],const float target_position[AXIS_COUNT],const float steps_per_unit[AXIS_COUNT], motion_plan_t* geometry);
/** Calculate master-step rate and acceleration limits for the moving axes.
 * Returns false without changing the outputs when validation fails.
 */
bool planner_calculate_axis_limits(const motion_plan_t* geometry,const CNC_Settings* settings,double* max_step_rate, double* max_step_acceleration);
/** Convert feed in units/minute and path length into master steps/second.
 * Returns false without changing step_rate for invalid inputs or results.
 */
bool planner_calculate_feed_step_rate(float feed_rate, double path_length,uint32_t total_steps, double* step_rate);
/** Return the lower positive finite step rate, or zero for invalid inputs. */
double planner_limit_step_rate(double requested_step_rate,double axis_limit);
/** Calculate the Euclidean path length from the four-axis step geometry.
 * Returns false without changing path_length for invalid or zero-length paths.
 */
bool planner_calculate_path_length(const motion_plan_t* geometry,const float steps_per_unit[AXIS_COUNT],double* path_length);

/** Copy and replan a segment; return false for invalid data or a full queue.
 * Motion segments must contain step geometry, rates, and look-ahead data.
 */
bool planner_buffer_enqueue(const motion_plan_segment_t *plan);
/** Return a pointer to a queued segment at offset from the read index.
 * The pointer refers to queue storage and may become invalid after queue changes.
 */
bool planner_buffer_peek(uint32_t offset, motion_plan_segment_t **plan);
/** Copy and release the oldest claimed block after it completes. Unclaimed
 * blocks may be removed only when there is no nonzero committed boundary.
 * The producer, claimant, and releaser must run in the same execution context.
 */
bool planner_buffer_dequeue(motion_plan_segment_t *destination);
/** Copy and claim the oldest unclaimed block, anchoring later replanning
 * to its committed exit speed. The caller owns the returned copy, which must
 * not overlap planner storage. Claimed blocks remain queued until released.
 * The producer, claimant, and releaser must run in the same execution context.
 * Hold and reset handling for claimed blocks is not implemented yet.
 */
bool planner_buffer_claim(motion_plan_segment_t *destination);
/** Return the number of segments currently queued. */
uint8_t planner_buffer_count(void);
/** Copy the position the planner will be at after all queued blocks run. */
bool planner_buffer_position(float position[AXIS_COUNT]);
/** Make the next claim start from rest: clear the committed boundary speed and
 * re-run look-ahead over the unclaimed blocks. Call only while stopped.
 * Returns false, leaving the last block unchanged, if look-ahead fails.
 */
bool planner_buffer_restart(void);


#endif // PLANNER_H