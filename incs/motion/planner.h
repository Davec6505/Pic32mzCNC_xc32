#ifndef PLANNER_H
#define PLANNER_H

/**
 * @file planner.h
 * @brief Motion planner interface.
 */

 
 #include "globals.h"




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
    dds_ramp_t acceleration;
    dds_ramp_t deceleration;

    uint32_t cruise_dds;
    uint32_t cruise_steps;

    /* Master event count, not the sum of all axis pulses. */
    uint32_t total_steps;
} motion_plan_t;



void planner_init(void);
static uint8_t planner_lut_index(uint32_t completed_steps,uint32_t ramp_steps);

int32_t planner_dds_at_tick(int32_t start_dds,int32_t end_dds,uint32_t completed_steps,uint32_t ramp_steps);

bool planner_create_plan(const planner_request_t *request,motion_plan_t *plan);

#endif // PLANNER_H