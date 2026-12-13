#include "planner.h"

#include <assert.h>
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    assert(planner_dds_at_step(10U, 100U, 0U, 20U) == 10U);
    assert(planner_dds_at_step(10U, 100U, 20U, 20U) == 100U);
    assert(planner_dds_at_step(10U, 100U, 21U, 20U) == 100U);
    assert(planner_dds_at_step(10U, 100U, 0U, 0U) == 100U);
    assert(planner_dds_at_step(7U, 7U, 15U, 20U) == 7U);

    assert(planner_dds_at_step(0U, 65536U, 128U, 255U) == 32960U);
    assert(planner_dds_at_step(65536U, 0U, 128U, 255U) == 32576U);
    assert(planner_dds_at_step(0U, 65536U, UINT32_MAX / 2U,
                               UINT32_MAX) == 32575U);
    assert(planner_dds_at_step(0U, 65536U, UINT32_MAX - 1U,
                               UINT32_MAX) == 65532U);

    uint32_t ascending = 0U;
    uint32_t descending = UINT32_MAX;
    for (uint32_t step = 0; step <= 255U; step++) {
        uint32_t next_up = planner_dds_at_step(0U, UINT32_MAX, step, 255U);
        uint32_t next_down = planner_dds_at_step(UINT32_MAX, 0U, step, 255U);
        assert(next_up >= ascending);
        assert(next_down <= descending);
        ascending = next_up;
        descending = next_down;
    }
    assert(ascending == UINT32_MAX);
    assert(descending == 0U);
    puts("Planner ramp tests passed");
    return 0;
}
