#ifndef KINEMATICS_H
#define KINEMATICS_H

#include "globals.h"

typedef struct {
    uint32_t total_steps;
    double start_speed;       // steps/s
    double end_speed;         // steps/s
    double max_speed;         // steps/s
    double max_acceleration;  // steps/s²
    double max_jerk;          // steps/s³
} kinematics_input_t;

typedef struct {
    double peak_speed;             // steps/s
    double acceleration_distance;  // master steps
    double cruise_distance;        // master steps
    double deceleration_distance;  // master steps

    double accel_jerk_time;        // seconds
    double accel_constant_time;
    double cruise_time;
    double decel_jerk_time;
    double decel_constant_time;
} kinematics_profile_t;

void kinematics_init_profile(kinematics_profile_t* profile);
bool calculate_kinematics_profile(const kinematics_input_t* input, kinematics_profile_t* profile);

#endif // KINEMATICS_H