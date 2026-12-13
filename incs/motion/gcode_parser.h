#ifndef GCODE_PARSER_H
#define GCODE_PARSER_H

#include <stdbool.h>

/* UART4 must be initialized before GCODE_Initialize(). */
void GCODE_Initialize(void);
void GCODE_Tasks(void);
bool GCODE_HasAlarm(void);

#endif
