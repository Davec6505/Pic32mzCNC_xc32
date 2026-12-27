#include "kinematics.h"

#include <assert.h>
#include <math.h>


void setup_kinematics_input(uint32_t total_steps, uint32_t start_speed, uint32_t end_speed, uint32_t max_speed, uint32_t max_acceleration, uint32_t max_jerk, kinematics_input_t *input) {
    input->total_steps = total_steps;
    input->start_speed = start_speed;
    input->end_speed = end_speed;
    input->max_speed = max_speed;
    input->max_acceleration = max_acceleration;
    input->max_jerk = max_jerk;
}

/**
 * 1: Planner recieves the move and determines it geometry and limits.
 * 2: Kinematics calculates the speed profile using the move and its limits.
 * 3: Planner then stores the calculated joint movements for execution in the queue.
 * 4: Stepper uses the plan to execute the joint movements.
 * 
 * Unit tests for the kinematics module
 * 5: What does one speed profile need?
 *  5.1: Maximum speed
 *  5.2: Acceleration & S-Curve (LUT) speed/distance
 *  5.3: Cruise speed/distance
 *  5.4: Direction (optional)
 *  5.5: Time (optional)
 *  5.6: Distance (optional)
 */

 int main(void) {

   // check the starting values of the speed profile
   kinematics_profile_t profile={0};
   kinematics_input_t input;

   // edge case: starting speed is zero ending speed is zero
   setup_kinematics_input(200, 0.0, 0.0, 100.0, 100.0, 1000.0, &input);
   bool success = calculate_kinematics_profile(&input, &profile);
   printf("Test1: accel="GR"%f"NC", cruise="GR"%f"NC", decel="GR"%f"NC", total="BL"%f"NC"\n", profile.acceleration_distance, profile.cruise_distance, profile.deceleration_distance, profile.acceleration_distance + profile.cruise_distance + profile.deceleration_distance);
   assert(success);
   assert(fabs(profile.acceleration_distance - 55.0) < 0.00001);
    assert(fabs(profile.cruise_distance - 90.0) < 0.00001);
    assert(fabs(profile.deceleration_distance - 55.0) < 0.00001);

   // edge case: exit speed is non-zero
   setup_kinematics_input(200, 0.0, 90.0, 100.0, 100.0, 1000.0, &input);
   success = calculate_kinematics_profile(&input, &profile);
   printf("Test2: accel="GR"%f"NC", cruise="GR"%f"NC", decel="GR"%f"NC", total="BL"%f"NC"\n", profile.acceleration_distance, profile.cruise_distance, profile.deceleration_distance, profile.acceleration_distance + profile.cruise_distance + profile.deceleration_distance);
   assert(success);
   assert(fabs(profile.acceleration_distance - 55.0) < 0.00001);
   assert(fabs(profile.cruise_distance - 126.0) < 0.00001);
   assert(fabs(profile.deceleration_distance - 19.0 ) < 0.00001);

   // edge case: no cruise distance, only acceleration and deceleration
   setup_kinematics_input(30, 0.0, 0.0, 50.0, 100.0, 1000.0, &input);
   success = calculate_kinematics_profile(&input, &profile);
   printf("Test3: accel="GR"%f"NC", cruise="GR"%f"NC", decel="GR"%f"NC", total="BL"%f"NC"\n", profile.acceleration_distance, profile.cruise_distance, profile.deceleration_distance, profile.acceleration_distance + profile.cruise_distance + profile.deceleration_distance);
   assert(success);
   assert(fabs(profile.acceleration_distance - 15.0) < 0.00001);
   assert(fabs(profile.cruise_distance - 0.0) < 0.00001);
   assert(fabs(profile.deceleration_distance - 15.0 ) < 0.00001);

   // edge case: max speed 100 test the search function
   setup_kinematics_input(30, 0.0, 0.0, 100.0, 100.0, 1000.0, &input);
   success = calculate_kinematics_profile(&input, &profile);
   printf("Test4: accel="GR"%f"NC", cruise="GR"%f"NC",peak="GR"%f"NC", decel="GR"%f"NC", total="BL"%f"NC"\n", profile.acceleration_distance, profile.cruise_distance, profile.peak_speed, profile.deceleration_distance, profile.acceleration_distance + profile.cruise_distance + profile.deceleration_distance);
   assert(success);
   assert(fabs(profile.acceleration_distance - 15.0) < 0.00001);
   assert(fabs(profile.cruise_distance - 0.0) < 0.00001);
   assert(fabs(profile.peak_speed - 50.0) < 0.00001);
   assert(fabs(profile.deceleration_distance - 15.0 ) < 0.00001);

   // edge case: very short distance move cannot fit full acceleration and deceleration distances
   setup_kinematics_input(30, 0.0, 90.0, 100.0, 100.0, 1000.0, &input);
   success = calculate_kinematics_profile(&input, &profile);
   printf("Test5: success="GR"%d"NC"\n", success);
   assert(!success);

   // edge case: jerk ramp test only acceleration phase nevermax acceleration
   setup_kinematics_input(2, 0.0, 0.0, 4.0, 100.0, 100.0, &input);
   success = calculate_kinematics_profile(&input, &profile);
   printf("Test6: jerk_t="GR"%f"NC", constant_t="GR"%f"NC", acc_d="GR"%f"NC", decel_d="GR"%f"NC", cruise_d="GR"%f"NC", total="BL"%f"NC"\n", 
      profile.accel_jerk_time, profile.accel_constant_time, profile.acceleration_distance, profile.deceleration_distance, profile.cruise_distance,  profile.acceleration_distance + profile.cruise_distance + profile.deceleration_distance);
   assert(success);
   assert(fabs(profile.accel_jerk_time - 0.2) < 0.00001);
   assert(fabs(profile.accel_constant_time - 0.0) < 0.00001);
   assert(fabs(profile.acceleration_distance - 0.8) < 0.00001);
   assert(fabs(profile.deceleration_distance - 0.8 ) < 0.00001);
   assert(fabs(profile.cruise_distance - 0.4) < 0.00001);
   
   // edge case: 2 ramps can have different shapes in the same move
   setup_kinematics_input(100, 0.0, 19.0, 20.0, 20.0, 100.0, &input);
   success = calculate_kinematics_profile(&input, &profile);
   printf("Test7: jerk_t="GR"%f"NC",decel_jerk_t="GR"%f"NC",const_acc_t="GR"%f"NC",decel_const_t="GR"%f"NC", acc_d="GR"%f"NC",decel_d="GR"%f"NC",cruise_d="GR"%f"NC",total="BL"%f"NC"\n", 
      profile.accel_jerk_time, 
      profile.decel_jerk_time,
      profile.accel_constant_time, 
      profile.decel_constant_time, 
      profile.acceleration_distance, 
      profile.deceleration_distance, 
      profile.cruise_distance,  
      profile.acceleration_distance + profile.cruise_distance + profile.deceleration_distance);
   assert(success);
   assert(fabs(profile.accel_jerk_time - 0.2) < 0.00001);
   assert(fabs(profile.decel_jerk_time - 0.1) < 0.00001);
   assert(fabs(profile.accel_constant_time - 0.8) < 0.00001);
   assert(fabs(profile.decel_constant_time - 0.0) < 0.00001);
   assert(fabs(profile.acceleration_distance - 12.0) < 0.00001);
   assert(fabs(profile.deceleration_distance - 3.90) < 0.00001);
   assert(fabs(profile.cruise_distance - 84.1) < 0.00001);
   

    return 0;
 }