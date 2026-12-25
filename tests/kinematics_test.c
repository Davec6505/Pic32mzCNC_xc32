#include "kinematics.h"

#include <assert.h>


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
    assert(dds_at_step(0U, 65536U, 0U, 255U) == 0U);
    // check the mid-point value of the speed profile
    assert(dds_at_step(0U, 65536U, 128U, 255U) == 32960U);
    // check return after 1 step
    assert(dds_at_step(0U, 65536U, 1U, 255U) == 3U);

    // check 255ramp length in steps after 1 step returns 393U at 100000 updates/sec approx 0.009 sps 109sec per step
    assert(dds_at_step(0U, 8589935U, 1U, 255U) == 393U);

    // Check that, for a 510-step ramp, the function still returns zero after one completed step, then returns 393 after two.
   assert(dds_at_step(0U, 8589935U, 1U, 510U) == 0U);
   assert(dds_at_step(0U, 8589935U, 2U, 510U) == 393U);

    return 0;
 }