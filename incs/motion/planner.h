#ifndef PLANNER_H
#define PLANNER_H

/**
 * @file planner.h
 * @brief Motion planner interface.
 */

 
 #include "globals.h"
#include "gcode/gcode_parser.h"
#include "kinematics.h"

#define DDS_PHASE_MODULUS 4294967296.0
#define DDS_MIN_ROUNDABLE_INCREMENT 0.5

#define PLANNER_BUFFER_SIZE 64U
#define PLANNER_DEFER_KINEMATICS bit(0)





typedef struct {
    /* Move geometry */
    int32_t axis_steps[AXIS_COUNT];
    uint32_t total_steps;          
    
    /* Master step events */
    uint32_t cruise_steps;

    /* Constraints needed for lookahead */
    uint32_t nominal_step_rate_dds;
    uint32_t max_acceleration_steps_per_s2;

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
    uint8_t flags;
    volatile uint32_t read_index;
    volatile uint32_t write_index;
} planner_buffer_t;



/** Clear the planner queue and set its X/Y/Z/A planned position.
 * Returns false for a null or non-finite position without changing the queue.
 */
bool planner_buffer_init(const float machine_position[AXIS_COUNT]);

/** Check a positive, finite feed step rate against DDS resolution. */
bool planner_feed_below_dds_resolution(double step_rate, double update_frequency);

/** Prepare and enqueue a G0/G1/G2/G3 block and its ordered actions.
 * On PLANNER_RESULT_PLANNED, plan receives the motion segment if present,
 * otherwise the first action. A zero-step move without actions returns
 * PLANNER_RESULT_NO_MOTION and still advances planned position.
 * A full queue or error leaves the queue and planned position unchanged.
 * Arcs and later commands are retained as uncalculated blocks until the queue
 * is reset; their kinematics and action execution are not implemented.
 */
planner_result_t planner_create_plan(const gcode_motion_block* block,motion_plan_segment_t* plan, double update_frequency);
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
/** Convert steps/second to a 32-bit DDS increment for update_frequency in Hz.
 * Returns false without changing dds_increment if the value is invalid or
 * cannot be represented.
 */
bool planner_step_rate_to_dds(double step_rate,double update_frequency, uint32_t* dds_increment);
/** Calculate the Euclidean path length from the four-axis step geometry.
 * Returns false without changing path_length for invalid or zero-length paths.
 */
bool planner_calculate_path_length(const motion_plan_t* geometry,const float steps_per_unit[AXIS_COUNT],double* path_length);

/** Copy a segment into the queue; return false for a null plan or full queue. */
bool planner_buffer_enqueue(const motion_plan_segment_t *plan);
/** Return a pointer to a queued segment at offset from the read index.
 * The pointer refers to queue storage and may become invalid after queue changes.
 */
bool planner_buffer_peek(uint32_t offset, motion_plan_segment_t **plan);
/** Copy and remove the oldest segment; return false for a null output or empty queue. */
bool planner_buffer_dequeue(motion_plan_segment_t *destination);
/** Return the number of segments currently queued. */
uint8_t planner_buffer_count(void);


#endif // PLANNER_H