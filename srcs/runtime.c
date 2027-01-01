#include "globals.h"


void CNC_ExecuteSet(uint8_t mask)
{
    bit_atomic_true(cnc_runtime.execute, mask);
}

uint8_t CNC_ExecuteTake(uint8_t mask)
{
    uint32_t events = bit_atomic_false(cnc_runtime.execute, (uint32_t)mask);
    bit_false(events, ~(uint32_t)mask);
    return (uint8_t)events;
}

void CNC_StepFault(uint8_t code, uint32_t detail)
{
    if (cnc_runtime.fault == CNC_FAULT_NONE) {
        cnc_runtime.fault_detail = detail;
        cnc_runtime.fault = code;
    }
    CNC_ExecuteSet(EXEC_ALARM);
}

void CNC_SampleLimits(uint32_t high_inputs)
{
    uint32_t active = LIMIT_AXIS_MASK;
    bit_false(active, high_inputs);

    uint32_t config = __atomic_load_n(&cnc_runtime.limit_config, __ATOMIC_ACQUIRE);
    if (bit_istrue(config, LIMIT_CONFIG_INVERT))
        bit_toggle(active, LIMIT_AXIS_MASK);
    __atomic_store_n(&cnc_runtime.limit_state, active, __ATOMIC_RELEASE);

    if (bit_istrue(config, LIMIT_CONFIG_HARD) &&
        bit_istrue(active, LIMIT_AXIS_MASK) &&
        cnc_runtime.state != STATE_HOMING && cnc_runtime.state != STATE_ALARM)
        CNC_ExecuteSet(EXEC_ALARM | EXEC_HARD_LIMIT);
}