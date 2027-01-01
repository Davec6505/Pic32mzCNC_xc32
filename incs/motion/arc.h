#ifndef ARC_H
#define ARC_H

/**
 * @file arc.h
 * @brief G2/G3 arc geometry. Pure calculation: no planner or hardware access.
 */

#include "globals.h"
#include "gcode/gcode_parser.h"

#define ARC_MAX_SEGMENTS 20000UL

typedef struct {
    float start[AXIS_COUNT];
    float target[AXIS_COUNT];
    float center[2];            /* Center in the plane axes axis_0 and axis_1. */
    float radius;
    float theta_start;
    float theta_step;
    uint8_t axis_0;
    uint8_t axis_1;
    uint32_t segments;
} arc_t;

/** Prepare an arc from start to target in machine millimetres.
 * The block supplies the plane, direction, and I/J/K or R words in its own
 * units. Returns false, leaving arc unchanged, for an impossible arc.
 * tolerance is the largest allowed chord error in millimetres.
 */
bool ARC_Prepare(arc_t* arc, const gcode_motion_block* block,
                const float start[AXIS_COUNT], const float target[AXIS_COUNT],
                float tolerance);

/** Position at the end of segment number index, counted from 1. The last
 * segment ends exactly at the target.
 */
void ARC_SegmentEnd(const arc_t* arc, uint32_t index, float position[AXIS_COUNT]);

#endif /* ARC_H */
