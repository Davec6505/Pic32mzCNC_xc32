#include "globals.h"
#include "gcode/gcode_parser.h"
#include "motion/planner.h"

#include <math.h>


bool GCODE_ServicePendingMotion(double update_frequency)
{
    if (!isfinite(update_frequency) || update_frequency <= 0.0)
        return false;

    gcode_motion_block block;
    motion_plan_segment_t plan = {0};

    if (GCODE_CurrentMotionBlock(&block) != 0)
        return true;

    planner_result_t result =
        planner_create_plan(&block, &plan, update_frequency);

    switch (result) {
        case PLANNER_RESULT_PLANNED:
        case PLANNER_RESULT_NO_MOTION:
            return GCODE_MotionBlockAccepted();

        case PLANNER_RESULT_INVALID_TARGET:
            return GCODE_MotionBlockRejected(GRBL_ERROR_INVALID_TARGET);

        case PLANNER_RESULT_ERROR:
            return false;//GCODE_MotionBlockRejected(GRBL_ERROR_INVALID);

        case PLANNER_RESULT_UNSUPPORTED_MOTION:
            return GCODE_MotionBlockRejected(GRBL_ERROR_UNSUPPORTED);

        case PLANNER_RESULT_INVALID_FEED:
            return GCODE_MotionBlockRejected(GRBL_ERROR_NO_FEED);

        case PLANNER_RESULT_FULL:
        case PLANNER_RESULT_PENDING:
            return true;
    }

    return false;
}