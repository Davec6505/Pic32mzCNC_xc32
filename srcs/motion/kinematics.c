#include "kinematics.h"

#include <math.h>

//local function prototypes
static void calculate_jerk_and_constant_time(double speed_change, double max_acceleration, double max_jerk, double *jerk_time, double *constant_time);
static double calculate_accel_decel_distance(double start_speed, double max_speed, double jerk_time, double constant_time);

void kinematics_init_profile(kinematics_profile_t* profile) {

    if(profile == NULL) {
        return;
    }

    profile->peak_speed = 0.0;
    profile->acceleration_distance = 0.0;
    profile->cruise_distance = 0.0;
    profile->deceleration_distance = 0.0;

    profile->accel_jerk_time = 0.0;
    profile->accel_constant_time = 0.0;
    profile->cruise_time = 0.0;
    profile->decel_jerk_time = 0.0;
    profile->decel_constant_time = 0.0;
}


bool calculate_kinematics_profile(const kinematics_input_t* input, kinematics_profile_t* profile) {

    if(input == NULL || profile == NULL) {
        return false;
    }

    //speeds must be finite and non-negative
    if(!isfinite(input->start_speed) || input->start_speed < 0.0 ||
       !isfinite(input->end_speed) || input->end_speed < 0.0 ||
       !isfinite(input->max_speed) || input->max_speed <= 0.0 ||
       !isfinite(input->max_acceleration) || input->max_acceleration <= 0.0 ||
       !isfinite(input->max_jerk) || input->max_jerk <= 0.0) {
        return false;
    }

    //start and end speed comparison
    if(input->start_speed > input->max_speed || input->end_speed > input->max_speed) {
        return false;
    }


    //calculate speed delta to reach max speed
    double speed_change = input->max_speed - input->start_speed;
    double decel_speed_change = input->max_speed - input->end_speed;


    //choose between the 2 ramp shapes based on whether the speed change can be achieved with just the jerk phases
    double accel_jerk_time, accel_constant_time = 0.0;
    double decel_jerk_time, decel_constant_time = 0.0;

    //calculate jerk and constant times for acceleration and deceleration
    calculate_jerk_and_constant_time(speed_change, input->max_acceleration, input->max_jerk, &accel_jerk_time, &accel_constant_time);
    calculate_jerk_and_constant_time(decel_speed_change, input->max_acceleration, input->max_jerk, &decel_jerk_time, &decel_constant_time);
  

    //calculate the candidate acceleration distance
    double accel_distance = calculate_accel_decel_distance(input->start_speed, input->max_speed, accel_jerk_time, accel_constant_time);
    double decel_distance = calculate_accel_decel_distance(input->end_speed, input->max_speed, decel_jerk_time, decel_constant_time);

    double peak_speed = input->max_speed;
    
    if(!isfinite(accel_distance + decel_distance)) {
        return false;
    }
    
    //check if the sum of acceleration and deceleration distances exceeds the total steps
    if(accel_distance + decel_distance > input->total_steps) {
        // get the largest speed between start and end that can fit within the total steps
        double lowest_peak_speed = fmax(input->start_speed, input->end_speed);
        double high = input->max_speed;
    
        // First check whether the lowest possible peak fits.
        calculate_jerk_and_constant_time(
            lowest_peak_speed - input->start_speed, input->max_acceleration, input->max_jerk,
            &accel_jerk_time, &accel_constant_time);
        calculate_jerk_and_constant_time(
            lowest_peak_speed - input->end_speed, input->max_acceleration, input->max_jerk,
            &decel_jerk_time, &decel_constant_time);
        // calculate the acceleration and deceleration distances for the largest speed that fits
        accel_distance = calculate_accel_decel_distance(
            input->start_speed, lowest_peak_speed, accel_jerk_time, accel_constant_time);
        decel_distance = calculate_accel_decel_distance(
            input->end_speed, lowest_peak_speed, decel_jerk_time, decel_constant_time);
    
        // calculate the initial cruise distance
        if(!isfinite(accel_distance + decel_distance) ||
           accel_distance + decel_distance > input->total_steps) {
            return false;
        }
  
        // low fits; high doesn't. Narrow the gap.
        for(int i = 0; i < 40; i++) {
            double trial = lowest_peak_speed + (high - lowest_peak_speed) * 0.5;
    
            if(trial == lowest_peak_speed || trial == high) {
                break;
            }
    
            calculate_jerk_and_constant_time(
                trial - input->start_speed, input->max_acceleration, input->max_jerk,
                &accel_jerk_time, &accel_constant_time);
            calculate_jerk_and_constant_time(
                trial - input->end_speed, input->max_acceleration, input->max_jerk,
                &decel_jerk_time, &decel_constant_time);
    
            accel_distance = calculate_accel_decel_distance(
                input->start_speed, trial, accel_jerk_time, accel_constant_time);
            decel_distance = calculate_accel_decel_distance(
                input->end_speed, trial, decel_jerk_time, decel_constant_time);
    
            if(!isfinite(accel_distance + decel_distance)) {
                return false;
            }
    
            if(accel_distance + decel_distance <= input->total_steps) {
                lowest_peak_speed = trial;   // Fits: try a higher speed.
            } else {
                high = trial;  // Doesn't fit: try a lower speed.
            }
        }
    
        peak_speed = lowest_peak_speed;
    
        // Recalculate using the final chosen speed.
        calculate_jerk_and_constant_time(
            peak_speed - input->start_speed, input->max_acceleration, input->max_jerk,
            &accel_jerk_time, &accel_constant_time);
        calculate_jerk_and_constant_time(
            peak_speed - input->end_speed, input->max_acceleration, input->max_jerk,
            &decel_jerk_time, &decel_constant_time);
    
        accel_distance = calculate_accel_decel_distance(
            input->start_speed, peak_speed, accel_jerk_time, accel_constant_time);
        decel_distance = calculate_accel_decel_distance(
            input->end_speed, peak_speed, decel_jerk_time, decel_constant_time);
    }
    
    double cruise_distance = input->total_steps - (accel_distance + decel_distance);
    double cruise_time = 0.0;

    //avoid divide by 0
    if(cruise_distance > 0.0) {
        if(peak_speed <= 0.0) {
            return false;
        }

        cruise_time = cruise_distance / peak_speed;

    }

    // Check for any invalid or negative values before proceeding.
    if(!isfinite(peak_speed) ||
           !isfinite(accel_distance) || accel_distance < 0.0 ||
           !isfinite(decel_distance) || decel_distance < 0.0 ||
           !isfinite(cruise_distance) || cruise_distance < 0.0 ||
           !isfinite(accel_jerk_time) || accel_jerk_time < 0.0 ||
           !isfinite(accel_constant_time) || accel_constant_time < 0.0 ||
           !isfinite(decel_jerk_time) || decel_jerk_time < 0.0 ||
           !isfinite(decel_constant_time) || decel_constant_time < 0.0 ||
           !isfinite(cruise_time) || cruise_time < 0.0) {
            return false;
    }

    //copy the calculated profile values into the output structure
    profile->peak_speed = peak_speed;
    
    profile->acceleration_distance = accel_distance;
    profile->cruise_distance = cruise_distance;
    profile->deceleration_distance = decel_distance;
    
    profile->accel_jerk_time = accel_jerk_time;
    profile->accel_constant_time = accel_constant_time;
    profile->cruise_time = cruise_time;
    profile->decel_jerk_time = decel_jerk_time;
    profile->decel_constant_time = decel_constant_time;
    
    return true;
}

/**Calculate ramp times for distance helper based on speed change, max acceleration, and max jerk
 * @brief Calculate jerk and constant times for a given speed change.
 *
 * @param speed_change The desired change in speed.
 * @param max_acceleration The maximum allowed acceleration.
 * @param max_jerk The maximum allowed jerk.
 * @param jerk_time Pointer to store the calculated jerk time.
 * @param constant_time Pointer to store the calculated constant time.
 */
static void calculate_jerk_and_constant_time(double speed_change, double max_acceleration, double max_jerk, double *jerk_time, double *constant_time) {
    // calculate how long it takes to reach max acceleration (h)
    *jerk_time = max_acceleration / max_jerk;
    //calculate how much speed the 2 jerk stages need if they reach max acceleration
    double jerk_speed_change = max_acceleration * (*jerk_time);
    // if the speed change is less than the speed change required by the jerk phases, adjust jerk time accordingly
    if(speed_change < jerk_speed_change) {
        *jerk_time = sqrt(speed_change / max_jerk);
        *constant_time = 0.0;
    } else {
        *constant_time = (speed_change - jerk_speed_change) / max_acceleration;
    }
}

/**
 * @brief Calculate the distance covered during acceleration or deceleration.
 *
 * @param start_speed The initial speed.
 * @param max_speed The peak speed.
 * @param jerk_time The time spent in the jerk phases.
 * @param constant_time The time spent at constant acceleration.
 * @return The distance covered during the acceleration or deceleration phase.
 */
static double calculate_accel_decel_distance(double start_speed, double max_speed, double jerk_time, double constant_time) {
    double accel_time = 2.0 * jerk_time + constant_time;
    return (start_speed + max_speed) * 0.5 * accel_time;
}


