#include "globals.h"


void CNC_ExecuteSet(uint8_t mask)
{
    uint32_t interrupt_state = __builtin_disable_interrupts();
    bit_true(cnc_runtime.execute, mask);
    __builtin_mtc0(12, 0, interrupt_state);
}

uint8_t CNC_ExecuteTake(uint8_t mask)
{
    uint32_t interrupt_state = __builtin_disable_interrupts();
    uint8_t events = cnc_runtime.execute & mask;
    bit_false(cnc_runtime.execute, mask);
    __builtin_mtc0(12, 0, interrupt_state);
    return events;
}