#ifndef PLANNER_H
#define PLANNER_H

/**
 * @file planner.h
 * @brief Motion planner interface.
 */

 
 #include "globals.h"


#define PLANNER_BUFFER_SIZE 64U


typedef struct {
    int32_t axis_steps[AXIS_COUNT];
    uint32_t nominal_feed_dds;
    /* Master step events per second squared, not DDS units per timer tick. */
    uint32_t max_acceleration_steps_per_s2;
} planner_request_t;

typedef struct {
    uint32_t start_dds;
    uint32_t end_dds;
    int64_t delta_dds;

    /* Completed master step events index the LUT. */
    uint32_t steps;
} dds_ramp_t;

typedef struct {
    /* Move geometry */
    int32_t axis_steps[AXIS_COUNT];
    uint32_t total_steps;           /* Master step events */

    /* Constraints needed for lookahead */
    uint32_t nominal_feed_dds;
    uint32_t max_acceleration_steps_per_s2;

    /* Calculated profile */
    uint32_t start_dds;
    uint32_t peak_dds;
    uint32_t end_dds;

    uint32_t accel_steps;
    uint32_t cruise_steps;
    uint32_t decel_steps;
} motion_plan_t;


typedef struct {
    motion_plan_t blocks[PLANNER_BUFFER_SIZE];

    volatile uint32_t read_index;
    volatile uint32_t write_index;
} planner_buffer_t;



bool planner_buffer_init(void);

uint32_t planner_dds_at_step(uint32_t start_dds, uint32_t end_dds,
                             uint32_t completed_steps, uint32_t ramp_steps);
bool planner_create_plan(const planner_request_t *request,motion_plan_t *plan);


bool planner_buffer_enqueue(const motion_plan_t *plan);
bool planner_buffer_peek(uint32_t offset, motion_plan_t **plan);
bool planner_buffer_dequeue(motion_plan_t *destination);
uint8_t planner_buffer_count(void);


#endif // PLANNER_H