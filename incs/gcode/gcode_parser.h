#ifndef GCODE_PARSER_H
#define GCODE_PARSER_H

#include <globals.h>
#include "settings.h"
#include "peripheral/uart4.h"
#include "peripheral/uart_utils.h"

#define GCODE_LINE_SIZE 80U
#define GCODE_QUEUE_SIZE 8U
#define GCODE_LINE_OVERFLOW bit(0)

typedef struct {
    char line[GCODE_LINE_SIZE];
    size_t length;
    uint8_t flags;
} gcode_command;

typedef struct {
    gcode_command commands[GCODE_QUEUE_SIZE];
    size_t head;
    size_t tail;
    size_t count;
} gcode_command_fifo;

/* UART4 must be initialized before GCODE_Initialize(). */
void GCODE_Initialize(void);
void GCODE_Tasks(void);
bool GCODE_HasAlarm(void);

#endif
