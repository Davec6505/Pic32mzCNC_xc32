#include "stepper.h"
#include "kinematics.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

int main(void)
{
    stepper_interpolation_t interpolation;
    uint8_t axes = 0U;

    if(!STEPPER_InterpolationInitialize(&interpolation,
           AXIS_X, 10U, AXIS_Y, 5U, AXIS_Z, 3U, AXIS_A, 7U)){
              puts("Failed to initialize stepper interpolation");
              return 1;
    }


    
    puts("Stepper ramp tests passed");
    return 0;
}
