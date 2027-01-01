#include "arc.h"

#include <math.h>
#include <string.h>

#define ARC_MM_PER_INCH         25.4f
#define ARC_ANGULAR_EPSILON     5.0e-7f
#define ARC_TWO_PI              6.28318530717958647692f

bool ARC_Prepare(arc_t* arc, const gcode_motion_block* block,
                 const float start[AXIS_COUNT], const float target[AXIS_COUNT],
                 float tolerance)
{
    if (arc == NULL || block == NULL || start == NULL || target == NULL ||
        !isfinite(tolerance) || tolerance <= 0.0f)
        return false;

    arc_t next;
    float scale = block->modal.units == G20 ? ARC_MM_PER_INCH : 1.0f;

    switch (block->modal.plane) {
        case G17: next.axis_0 = AXIS_X; next.axis_1 = AXIS_Y; break;
        case G18: next.axis_0 = AXIS_Z; next.axis_1 = AXIS_X; break;
        case G19: next.axis_0 = AXIS_Y; next.axis_1 = AXIS_Z; break;
        default: return false;
    }

    float x = target[next.axis_0] - start[next.axis_0];
    float y = target[next.axis_1] - start[next.axis_1];
    float offset_0;
    float offset_1;

    if (bit_istrue(block->flags, GCODE_ARC_RADIUS_WORD)) {
        float radius = block->arc_radius * scale;
        float chord = hypotf(x, y);

        /* A radius word cannot describe a full circle. */
        if (chord == 0.0f)
            return false;
        float h = 4.0f * radius * radius - x * x - y * y;
        if (h < 0.0f)
            return false;
        h = -sqrtf(h) / chord;
        if (block->modal.motion == G3)
            h = -h;
        if (radius < 0.0f)
            h = -h;
        offset_0 = 0.5f * (x - y * h);
        offset_1 = 0.5f * (y + x * h);
    } else {
        offset_0 = block->arc_offsets[next.axis_0] * scale;
        offset_1 = block->arc_offsets[next.axis_1] * scale;
    }

    next.center[0] = start[next.axis_0] + offset_0;
    next.center[1] = start[next.axis_1] + offset_1;
    next.radius = hypotf(offset_0, offset_1);
    if (!isfinite(next.radius) || next.radius <= 0.0f)
        return false;

    /* The target must lie on the circle, within GRBL's tolerances. */
    float target_radius = hypotf(target[next.axis_0] - next.center[0],
                                 target[next.axis_1] - next.center[1]);
    float delta_radius = fabsf(target_radius - next.radius);
    if (delta_radius > 0.005f &&
        (delta_radius > 0.5f || delta_radius > 0.001f * next.radius))
        return false;

    float start_0 = -offset_0;
    float start_1 = -offset_1;
    float end_0 = target[next.axis_0] - next.center[0];
    float end_1 = target[next.axis_1] - next.center[1];
    float travel = atan2f(start_0 * end_1 - start_1 * end_0,
                          start_0 * end_0 + start_1 * end_1);

    if (block->modal.motion == G2) {
        if (travel >= -ARC_ANGULAR_EPSILON)
            travel -= ARC_TWO_PI;
    } else if (travel <= ARC_ANGULAR_EPSILON) {
        travel += ARC_TWO_PI;
    }

    float chord_limit = tolerance * (2.0f * next.radius - tolerance);
    float segments = 1.0f;
    if (chord_limit > 0.0f)
        segments = floorf(fabsf(0.5f * travel * next.radius) / sqrtf(chord_limit));
    if (!isfinite(segments) || segments > (float)ARC_MAX_SEGMENTS)
        return false;
    if (segments < 1.0f)
        segments = 1.0f;

    next.segments = (uint32_t)segments;
    next.theta_start = atan2f(start_1, start_0);
    next.theta_step = travel / segments;
    memcpy(next.start, start, sizeof(next.start));
    memcpy(next.target, target, sizeof(next.target));
    *arc = next;
    return true;
}

void ARC_SegmentEnd(const arc_t* arc, uint32_t index, float position[AXIS_COUNT])
{
    if (index >= arc->segments) {
        memcpy(position, arc->target, sizeof(arc->target));
        return;
    }

    float fraction = (float)index / (float)arc->segments;
    float angle = arc->theta_start + (float)index * arc->theta_step;

    for (unsigned int axis = 0U; axis < AXIS_COUNT; axis++)
        position[axis] = arc->start[axis] + (arc->target[axis] - arc->start[axis]) * fraction;
    position[arc->axis_0] = arc->center[0] + arc->radius * cosf(angle);
    position[arc->axis_1] = arc->center[1] + arc->radius * sinf(angle);
}
