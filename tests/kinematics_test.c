#include "kinematics.h"

#include <assert.h>
#include <math.h>


/**
 * 1: Planner recieves the move and determines it geometry and limits.
 * 2: Kinematics calculates the speed profile using the move and its limits.
 * 3: Planner then stores the calculated joint movements for execution in the queue.
 * 4: Stepper uses the plan to execute the joint movements.
 * 
 * Unit tests for the kinematics module
 * 5: What does one speed profile need?
 *  5.1: Maximum speed
 *  5.2: Acceleration speed/distance
 *  5.3: Cruise speed/distance
 *  5.4: Direction (optional)
 *  5.5: Time (optional)
 *  5.6: Distance (optional)
 */

 int main(void) {
    uint16_t initial_delay = 0;
    assert(KINEMATICS_CalculateInitialDelay(781250U, 16000.0, &initial_delay));
    assert(initial_delay == 5905U);
    initial_delay = 123U;
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 1.0, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 0.0, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, NAN, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(0U, 16000.0, &initial_delay));
    assert(!KINEMATICS_CalculateInitialDelay(781250U, 16000.0, NULL));
    assert(initial_delay == 123U);

    return 0;
 }