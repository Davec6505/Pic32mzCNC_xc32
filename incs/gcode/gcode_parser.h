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

typedef struct {
    float axis_values[AXIS_COUNT];  // Values as programmed
    uint8_t axis_words;             // Which axes appeared
    GCODE_ParserState modal;        // Proposed modes and feed rate
} gcode_motion_block;


/* UART4 must be initialized before GCODE_Initialize(). */
void GCODE_Initialize(void);
void GCODE_Tasks(void);
bool GCODE_HasAlarm(void);

/**
 * @brief Retrieve the current motion block holding the latest moves.
 * @param block Pointer to the motion block structure to be filled.
 * @return 0 if successful, -1 if the motion block is not valid.
 */
int16_t GCODE_CurrentMotionBlock(gcode_motion_block* block);
/**
 * @brief Mark the current motion block as accepted. This sets the accepted motion flag.
 */
bool GCODE_MotionBlockAccepted(void);
/**
 * @brief Reject the current pending motion block with a protocol error response.
 * @param response GRBL error response to send for the rejected block.
 */
bool GCODE_MotionBlockRejected(const char* response);
/**
 * @brief Restore the planner to the current machine position.
 * @return true if the planner was successfully synchronized, false otherwise.
 */
bool GCODE_SynchronizePlanner(void);
/**
 * @brief Retrieve the current work offset in user units.
 * @param offset Array to store the work offset.
 * @return true if the offset was successfully retrieved, false otherwise.
 */
bool GCODE_GetMachinePosition(float position[AXIS_COUNT]);

motion_target_result_t GCODE_CalculateMotionTarget(const gcode_motion_block* block,const float start_position[AXIS_COUNT],float target_position[AXIS_COUNT]);

#endif
