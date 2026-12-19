#ifndef PLANNER_H
#define PLANNER_H

/**
 * @file planner.h
 * @brief Motion planner interface.
 */

 
 #include "globals.h"
#include "gcode/gcode_parser.h"



#define PLANNER_BUFFER_SIZE 64U




typedef struct {
    uint32_t start_step_rate_dds;
    uint32_t end_step_rate_dds;
    int64_t delta_step_rate_dds;

    /* Completed master step events index the LUT. */
    uint32_t steps;
} dds_ramp_t;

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

typedef struct {
    dds_ramp_t accel;
    dds_ramp_t decel;
    motion_plan_t cruise;
} motion_plan_segment_t;


typedef struct {
    motion_plan_segment_t blocks[PLANNER_BUFFER_SIZE];
    float planned_position[AXIS_COUNT];
    volatile uint32_t read_index;
    volatile uint32_t write_index;
} planner_buffer_t;



bool planner_buffer_init(const float machine_position[AXIS_COUNT]);

uint32_t planner_dds_at_step(uint32_t start_dds, uint32_t end_dds,uint32_t completed_steps, uint32_t ramp_steps);
planner_result_t planner_create_plan(const gcode_motion_block* block,motion_plan_segment_t* plan, double update_frequency);
planner_geometry_result_t planner_calculate_geometry(const float start_position[AXIS_COUNT],const float target_position[AXIS_COUNT],const float steps_per_unit[AXIS_COUNT], motion_plan_t* geometry);
bool planner_calculate_axis_limits(const motion_plan_t* geometry,const CNC_Settings* settings,double* max_step_rate, double* max_step_acceleration);
bool planner_calculate_feed_step_rate(float feed_rate, double path_length,uint32_t total_steps, double* step_rate);
double planner_limit_step_rate(double requested_step_rate,double axis_limit);
bool planner_step_rate_to_dds(double step_rate,double update_frequency, uint32_t* dds_increment);
bool planner_calculate_path_length(const motion_plan_t* geometry,const float steps_per_unit[AXIS_COUNT],double* path_length);

bool planner_buffer_enqueue(const motion_plan_segment_t *plan);
bool planner_buffer_peek(uint32_t offset, motion_plan_segment_t **plan);
bool planner_buffer_dequeue(motion_plan_segment_t *destination);
uint8_t planner_buffer_count(void);


#endif // PLANNER_H