#ifndef GCODE_PARSER_H
#define GCODE_PARSER_H

#include <globals.h>
#include "settings.h"
#include "peripheral/uart4.h"
#include "peripheral/uart_utils.h"

#define GCODE_LINE_SIZE 80U
#define GCODE_QUEUE_SIZE 8U
#define GCODE_LINE_OVERFLOW bit(0)
#define GCODE_MACHINE_COORDINATES bit(0)
#define GCODE_LINE_NUMBER_PRESENT bit(1)
#define GCODE_SPINDLE_ACTION bit(2)
#define GCODE_COOLANT_ACTION bit(3)
#define GCODE_DWELL_ACTION bit(4)
#define GCODE_PROGRAM_FLOW_ACTION bit(5)
#define GCODE_ARC_RADIUS_WORD bit(6)
#define GCODE_JOG_ACTION bit(7)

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

typedef enum {
    GCODE_SYSTEM_NONE,
    GCODE_SYSTEM_HOME
} gcode_system_command_t;

typedef struct {
    char source[GCODE_LINE_SIZE];  // Normalized command as received
    float axis_values[AXIS_COUNT];  // Values as programmed
    float arc_offsets[3];           // I/J/K, in programmed units
    float arc_radius;               // R, in programmed units
    float dwell_seconds;            // G4 duration, if requested
    float parameter_p;
    float parameter_l;
    uint16_t nonmodal_command;
    uint16_t tool_length_command;
    gcode_system_command_t system_command;
    uint8_t axis_words;             // Which axes appeared
    uint8_t arc_offset_words;       // Which of I/J/K appeared
    uint8_t flags;                  // Non-modal block options
    uint8_t program_flow;           // M0, M2 or M30 when requested
    uint32_t line_number;           // Optional streamed line number
    GCODE_ParserState modal;        // Proposed modes and feed rate
} gcode_motion_block;


/** Initialize protocol state and settings and schedule the GRBL welcome banner.
 * UART4 must already be initialized; planner synchronization is separate.
 */
void GCODE_Initialize(void);

/** Service UART input, realtime events, queued commands, and pending output. */
void GCODE_Tasks(double update_frequency);

/** Return true for an alarm state or an unacknowledged UART receive error. */
bool GCODE_HasAlarm(void);

/** Enter a reset-required alarm and discard unprocessed commands and input.
 * Already pending output is retained; this does not stop physical motion.
 */
void GCODE_EnterCriticalAlarm(void);

/** Enter a reset-required alarm and respond to a failed pending planner command
 * with a diagnostic and GRBL error:9; no ALARM code is assigned to this fault.
 */
void GCODE_ReportPlannerFault(void);

/** Enter a reset-required alarm and send message (for example an ALARM:n
 * line). message must remain valid until the protocol task has sent it.
 */
void GCODE_ReportAlarm(const char* message);

/**
 * Copy the pending, undecided motion block to block.
 * Returns 0 on success or -1 for a null destination or no undecided block.
 */
int16_t GCODE_CurrentMotionBlock(gcode_motion_block* block);

/**
 * Mark a pending block accepted. The protocol task later commits its modal
 * state and sends ok. Returns false if no undecided block exists.
 */
bool GCODE_MotionBlockAccepted(void);

/**
 * Mark a pending block rejected without committing its proposed modal state.
 * response must remain valid until the protocol task sends it. Returns false
 * for a null response or when no undecided block exists.
 */
bool GCODE_MotionBlockRejected(const char* response);

/**
 * Clear the planner queue and synchronize it to the current machine position.
 * Returns false if the position or planner initialization is invalid.
 */
bool GCODE_SynchronizePlanner(void);

/**
 * Convert the current X/Y/Z/A machine step positions to user units.
 * Returns false for a null output or invalid axis scaling; the output may be
 * partially written on failure.
 */
bool GCODE_GetMachinePosition(float position[AXIS_COUNT]);

/**
 * Calculate the X/Y/Z/A machine target from a block and starting position,
 * applying its units, distance mode, and work offsets. All pointers must be
 * valid. The target is usable only when MOTION_TARGET_OK is returned; other
 * results distinguish an invalid target, settings, or coordinate offset.
 */
motion_target_result_t GCODE_CalculateMotionTarget(const gcode_motion_block* block,const float start_position[AXIS_COUNT],float target_position[AXIS_COUNT]);

#endif
