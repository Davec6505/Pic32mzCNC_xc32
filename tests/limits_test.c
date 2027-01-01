#include "globals.h"

#include <assert.h>
#include <stdio.h>

CNC_RuntimeState cnc_runtime;

int main(void)
{
    cnc_runtime.state = STATE_IDLE;
    CNC_SampleLimits(LIMIT_AXIS_MASK);
    assert(cnc_runtime.limit_state == 0U);
    assert(cnc_runtime.execute == 0U);

    uint32_t high_inputs = LIMIT_AXIS_MASK;
    bit_false(high_inputs, bit(AXIS_X));
    CNC_SampleLimits(high_inputs);
    assert(cnc_runtime.limit_state == bit(AXIS_X));
    assert(cnc_runtime.execute == 0U);

    cnc_runtime.limit_config = LIMIT_CONFIG_HARD;
    CNC_ExecuteSet(EXEC_FEED_HOLD);
    CNC_SampleLimits(high_inputs);
    assert(bit_istrue(cnc_runtime.execute, EXEC_ALARM));
    assert(bit_istrue(cnc_runtime.execute, EXEC_HARD_LIMIT));
    assert(bit_istrue(cnc_runtime.execute, EXEC_FEED_HOLD));
    CNC_SampleLimits(LIMIT_AXIS_MASK);
    assert(cnc_runtime.limit_state == 0U);
    assert(bit_istrue(cnc_runtime.execute, EXEC_HARD_LIMIT));
    (void)CNC_ExecuteTake(EXEC_ALARM | EXEC_HARD_LIMIT | EXEC_FEED_HOLD);

    cnc_runtime.limit_config = LIMIT_CONFIG_HARD | LIMIT_CONFIG_INVERT;
    CNC_SampleLimits(0U);
    assert(cnc_runtime.limit_state == 0U);
    assert(cnc_runtime.execute == 0U);
    CNC_SampleLimits(bit(AXIS_Y) | bit(AXIS_Z));
    assert(cnc_runtime.limit_state == (bit(AXIS_Y) | bit(AXIS_Z)));
    assert(CNC_ExecuteTake(EXEC_ALARM | EXEC_HARD_LIMIT) ==
           (EXEC_ALARM | EXEC_HARD_LIMIT));

    cnc_runtime.state = STATE_HOMING;
    CNC_SampleLimits(bit(AXIS_Y));
    assert(cnc_runtime.limit_state == bit(AXIS_Y));
    assert(cnc_runtime.execute == 0U);
    cnc_runtime.state = STATE_ALARM;
    CNC_SampleLimits(bit(AXIS_Y));
    assert(cnc_runtime.execute == 0U);

    #if defined(_A_PIN)
    cnc_runtime.state = STATE_IDLE;
    CNC_SampleLimits(bit(AXIS_A));
    assert(cnc_runtime.limit_state == bit(AXIS_A));
    assert(bit_istrue(cnc_runtime.execute, EXEC_HARD_LIMIT));
    #endif

    puts("Limit sampling tests passed");
    return 0;
}
