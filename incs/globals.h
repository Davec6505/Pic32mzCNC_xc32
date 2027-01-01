#ifndef GLOBALS_H
#define GLOBALS_H

#include <xc.h>

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <stdarg.h>
#include <string.h>

#include <errno.h>




/**
 * @file globals.h
 * @brief Global definitions and macros for the system.
 */
#define WCS_COUNT 6
#define AXIS_COUNT 4

/* GRBL protocol messages. */
#define GRBL_BANNER             "Grbl 1.1h ['$' for help]\r\n"
/* The firmware reports when it was built so you can tell which image is running;
 * host tests use a fixed string because each file is compiled at its own time. */
#if defined(__XC32)
#define GRBL_BUILD_STAMP        __DATE__ " " __TIME__
#else
#define GRBL_BUILD_STAMP        "host"
#endif
#define GRBL_BUILD_INFO         "[VER:1.1h.20261213:Pic32mzCNC " GRBL_BUILD_STAMP "]\r\n" \
                                "[OPT:,64,1023]\r\nok\r\n"
#define GRBL_OK                 "ok\r\n"
#define GRBL_ERROR_UNSUPPORTED  "error:20\r\n"
#define GRBL_ERROR_LINE_LONG    "error:11\r\n"
#define GRBL_ERROR_IDLE         "error:8\r\n"
#define GRBL_ERROR_ALARM        "error:9\r\n"
#define GRBL_ERROR_INVALID      "error:3\r\n"
#define GRBL_ERROR_EXPECTED_LETTER "error:1\r\n"
#define GRBL_ERROR_BAD_NUMBER   "error:2\r\n"
#define GRBL_ERROR_NEGATIVE     "error:4\r\n"
#define GRBL_ERROR_HOMING_DISABLED "error:5\r\n"
#define GRBL_ERROR_MODAL_GROUP  "error:21\r\n"
#define GRBL_ERROR_NO_FEED      "error:22\r\n"
#define GRBL_ERROR_INTEGER      "error:23\r\n"
#define GRBL_ERROR_AXIS_CONFLICT "error:24\r\n"
#define GRBL_ERROR_WORD_REPEATED "error:25\r\n"
#define GRBL_ERROR_NO_AXIS     "error:26\r\n"
#define GRBL_ERROR_LINE_NUMBER "error:27\r\n"
#define GRBL_ERROR_MISSING_VALUE "error:28\r\n"
#define GRBL_ERROR_G53_MOTION  "error:30\r\n"
#define GRBL_ERROR_AXIS_WITHOUT_MOTION "error:31\r\n"
#define GRBL_ERROR_ARC_PLANE_AXIS "error:32\r\n"
#define GRBL_ERROR_INVALID_TARGET "error:33\r\n"
#define GRBL_ERROR_ARC_OFFSETS "error:35\r\n"
#define GRBL_ERROR_UNUSED_WORDS "error:36\r\n"
#define GRBL_ERROR_TOOL_LENGTH_AXIS "error:37\r\n"
#define GRBL_ERROR_TOOL_NUMBER "error:38\r\n"
#define GRBL_MSG_RX_ERROR       "[MSG:RX error; reset required]\r\n"
#define GRBL_MSG_SETTINGS_ERROR "[MSG:Settings save failed]\r\nerror:20\r\n"
#define GRBL_MSG_PARSER_ERROR   "[MSG:Parser state report failed]\r\nerror:20\r\n"
#define GRBL_MSG_PARAMETERS_ERROR "[MSG:Parameter report failed]\r\n" GRBL_ERROR_UNSUPPORTED
#define GRBL_MSG_STATUS_ERROR   "[MSG:Status report failed]\r\n"
#define GRBL_MSG_CHECK_ENABLED  "[MSG:Enabled]\r\nok\r\n"
#define GRBL_MSG_CHECK_DISABLED "[MSG:Disabled]\r\nok\r\n"
#define GRBL_MSG_UNLOCKED       "[MSG:Caution: Unlocked]\r\n" GRBL_OK
#define GRBL_MSG_PLANNER_ERROR  "[MSG:Planner fault; reset required]\r\n" GRBL_ERROR_ALARM
#define GRBL_BANNER_ABORT       GRBL_BANNER "ALARM:3\r\n"
#define GRBL_ALARM_HARD_LIMIT   "ALARM:1\r\n"
#define GRBL_ALARM_HOMING_PULLOFF "ALARM:8\r\n"
#define GRBL_ALARM_HOMING_SEARCH  "ALARM:9\r\n"
#define GRBL_BANNER_HARD_LIMIT  GRBL_BANNER GRBL_ALARM_HARD_LIMIT
#define GRBL_MSG_RESTORE         "[MSG:Restoring defaults]\r\n" GRBL_OK
#define GRBL_MSG_PROGRAM_END     "[MSG:Pgm End]\r\n" GRBL_OK
#define GRBL_MSG_MOTION_VALIDATION_ERROR "[MSG:Motion validation failed]\r\n" GRBL_ERROR_UNSUPPORTED
#define GRBL_HELP               "[HLP:$$ $# $n=value $I $G $C $X $H $J=line]\r\n" GRBL_OK
#define GRBL_MSG_PULSE_DEFAULTED "[MSG:$0 invalid; using 10us]\r\n"
#define GRBL_MSG_TIMER_ERROR "[MSG:Timer4 frequency invalid; pulse timing unavailable]\r\n"
#define GCODE_MAX_LINE_NUMBER 10000000U
#define GCODE_MAX_TOOL_NUMBER UINT8_MAX

/**
 * @brief Global definitions for the system GCODES
 */
#define G0 0U    // G0: Rapid motion
#define G1 01U    // G1: Linear motion
#define G2 02U    // G2: Clockwise arc
#define G3 03U    // G3: Counter-clockwise arc
#define G4 04U    // G4: Dwell
#define G5 05U    // G5: High-speed machining (if supported)
#define G10 10U
#define G17 17U // G17: XY plane selection
#define G18 18U // G18: ZX plane selection
#define G19 19U // G19: YZ plane selection

#define G20 20U // G20: Inches mode
#define G21 21U // G21: Millimeters mode
#define G28 28U
#define G28_1 281U
#define G30 30U
#define G30_1 301U

#define G38_2 382U // G38.2: Probe toward workpiece, stop on contact (if supported)
#define G38_3 383U // G38.3: Probe toward workpiece, retract on contact (if supported)
#define G38_4 384U
#define G38_5 385U

#define G40 40U // Cutter radius compensation off
#define G43_1 431U
#define G49 49U
#define G53 53U // G53: Non-modal machine coordinates
#define G54 54U    // G54: Work coordinate system 1
#define G55 55U    // G55: Work coordinate system 2
#define G56 56U    // G56: Work coordinate system 3
#define G57 57U    // G57: Work coordinate system 4
#define G58 58U    // G58: Work coordinate system 5
#define G59 59U    // G59: Work coordinate system 6
#define G61 61U // Exact path mode
#define G80 80U // Cancel motion mode

#define G90 90U // G90: Absolute distance mode
#define G91 91U // G91: Incremental distance mode
#define G91_1 911U
#define G92 92U
#define G92_1 921U
#define G93 93U // G93: Inverse-time feed rate
#define G94 94U // G94: Units-per-minute feed rate

#define M0 0U // Program pause
#define M1 1U // Optional pause (ignored)
#define M2 2U // Program end
#define M3 3U // Spindle clockwise
#define M4 4U // Spindle counterclockwise
#define M5 5U // Spindle off
#define M7 7U // Mist coolant
#define M8 8U // Flood coolant
#define M9 9U // Coolant off
#define M30 30U // Program end

/** 
 * @brief Define whether the A axis is rotary or linear
 */
#define A_AXIS_ROTARY  0  // 0 = linear, 1 = rotary

typedef enum {
    AXIS_X = 0,
    AXIS_Y,
    AXIS_Z,
    AXIS_A,
    NUM_AXIS = AXIS_COUNT
} E_AXIS;


//RESULT ENUMS FOR PLANNER , MOTION AND GEOMETRY
typedef enum {
    PLANNER_RESULT_ERROR = 0,
    PLANNER_RESULT_NO_MOTION,
    PLANNER_RESULT_PLANNED,
    PLANNER_RESULT_FULL,
    PLANNER_RESULT_PENDING,
    PLANNER_RESULT_INVALID_TARGET,
    PLANNER_RESULT_UNSUPPORTED_MOTION,
    PLANNER_RESULT_INVALID_FEED
} planner_result_t;

typedef enum {
    MOTION_TARGET_OK,
    MOTION_TARGET_INVALID,
    MOTION_TARGET_BAD_SETTINGS,
    MOTION_TARGET_OFFSET_ERROR
} motion_target_result_t;


typedef enum {
    PLANNER_GEOMETRY_OK,
    PLANNER_GEOMETRY_INVALID_MOVE,
    PLANNER_GEOMETRY_ERROR
} planner_geometry_result_t;


struct stepper_move;
extern struct stepper_move stepper_move;

struct segment_buffer;
extern struct segment_buffer segment_buffer;


/**
 * @brief Core frequency of the system
 */
#define CORE_FREQ 200000000UL


/**
 * @brief Peripheral Bus Clock divider values
 */
#define PBCLK_1DIV 0UL // Peripheral Bus Clock divider x 1
#define PBCLK_2DIV 1UL // Peripheral Bus Clock divider x 2
#define PBCLK_3DIV 2UL // Peripheral Bus Clock divider x 3
#define PBCLK_4DIV 3UL // Peripheral Bus Clock divider x 4
#define PBCLK_5DIV 4UL // Peripheral Bus Clock divider x 5
#define PBCLK_6DIV 5UL // Peripheral Bus Clock divider x 6
#define PBCLK_7DIV 6UL // Peripheral Bus Clock divider x 7

/**
 * @brief Peripheral Bus Clock 3 frequency
 */
#define PBCLK3_FREQ (CORE_FREQ / (PBCLK_4DIV + 1UL)) //200mhz / 4 = 50mhz

#if !defined(CORE_FREQ)
#error "CORE_FREQ must be defined"
#endif


/**
 *  @brief Delay macros
 */
#define delay_ms(ms)  CORETIMER_DelayMs(ms)

/**
 *@brief Bit field and masking macros
 */
#define bit(n)              (1 << (n))
#define bit_true(x,mask)    ((x) |= (mask))
#define bit_false(x,mask)   ((x) &= ~(mask))
#define bit_toggle(x,mask)  ((x) ^= (mask))
#define bit_istrue(x,mask)  (((x) & (mask)) != 0)
#define bit_isfalse(x,mask) (((x) & (mask)) == 0)
#define bit_atomic_true(x,mask) \
    (__atomic_fetch_or(&(x), (mask), __ATOMIC_ACQ_REL))
#define bit_atomic_false(x,mask) \
    (__atomic_fetch_and(&(x), ~(mask), __ATOMIC_ACQ_REL))
#define bit_atomic_istrue(x,mask) \
    bit_istrue(__atomic_load_n(&(x), __ATOMIC_ACQUIRE), (mask))
#define bit_atomic_isfalse(x,mask) \
    bit_isfalse(__atomic_load_n(&(x), __ATOMIC_ACQUIRE), (mask))

/* Realtime execution events. Multiple events may be pending simultaneously. */
#define EXEC_STATUS_REPORT  bit(0)
#define EXEC_CYCLE_START    bit(1)
#define EXEC_CYCLE_STOP     bit(2)
#define EXEC_FEED_HOLD      bit(3)
#define EXEC_RESET          bit(4)
#define EXEC_ALARM          bit(5)
#define EXEC_CRIT_EVENT     bit(6)
#define EXEC_HARD_LIMIT     bit(7)

#define LIMIT_CONFIG_INVERT bit(0)
#define LIMIT_CONFIG_HARD   bit(1)
#if defined(_A_PIN)
#define LIMIT_AXIS_MASK     (bit(AXIS_X) | bit(AXIS_Y) | bit(AXIS_Z) | bit(AXIS_A))
#else
#define LIMIT_AXIS_MASK     (bit(AXIS_X) | bit(AXIS_Y) | bit(AXIS_Z))
#endif

/* Alarm properties, separate from realtime events and the machine state. */
#define ALARM_RESET_REQUIRED bit(0)
/** @brief Indicates that the step pulse period has been defaulted */
#define SETTINGS_PULSE_DEFAULTED bit(0)
#define SETTINGS_TIMER_FAULT bit(1)

#define STEPPER_HOLD_ACTIVE bit(0)
#define STEPPER_BUFFER_ACTIVE bit(1)
#define STEPPER_BUFFER_DIRECTION_PENDING bit(2)

/* Grbl suspend-condition flags, maintained by the realtime coordinator. */
#define SUSPEND_HOLD_COMPLETE bit(0)

/* Independent coolant modes. */
#define GCODE_COOLANT_MIST  bit(0)
#define GCODE_COOLANT_FLOOD bit(1)

/* Grbl realtime characters are intercepted before line buffering. */
#define CMD_STATUS_REPORT '?'
#define CMD_CYCLE_START   '~'
#define CMD_FEED_HOLD     '!'
#define CMD_JOG_CANCEL    0x85U
#define CMD_RESET         0x18U

/* Exclusive Grbl machine states. */
typedef enum {
    STATE_IDLE = 0,
    STATE_INIT,
    STATE_QUEUED,
    STATE_CYCLE,
    STATE_HOLD,
    STATE_HOMING,
    STATE_ALARM,
    STATE_CHECK_MODE,
    STATE_JOG
} CNC_State;


/**
 *@brief Max and min macros
 */
#define max(a,b) (((a) > (b)) ? (a) : (b))
#define min(a,b) (((a) < (b)) ? (a) : (b))


/**
 * Global clock structure
 */
typedef struct{
    volatile uint32_t millis;
    volatile uint8_t m_flags;
} clk;
extern clk global_clk;

/**
 * @brief $G for ugs reporting
 */
typedef struct {
    uint16_t motion;          // Motion mode: G0=0, G1=1; G38.2 uses 382
    uint16_t tool_length_mode; // G49 or G43.1
    uint8_t wcs;              // 0=G54 through 5=G59
    uint8_t plane;            // 17, 18 or 19
    uint8_t units;            // 20=inches, 21=mm
    uint8_t distance;         // 90=absolute, 91=incremental
    uint8_t feed_mode;        // 93=inverse time, 94=units/min
    uint8_t spindle;          // 3=CW, 4=CCW, 5=off
    uint8_t coolant;
    uint8_t tool;
    float feed_rate;
    float spindle_speed;
} GCODE_ParserState;

/**
 * @brief Runtime state of the CNC machine
 */
typedef struct {
    volatile int32_t position_steps[AXIS_COUNT];
    bool position_referenced;
    volatile CNC_State state;
    volatile uint32_t execute; /* Word-sized for lock-free realtime event updates. */
    volatile uint32_t limit_config;
    volatile uint32_t limit_state;
    uint8_t suspend; /* Realtime coordinator and status reporting only. */
    uint8_t alarm_flags;
    uint16_t pulse_period;
    uint8_t settings_flags;
    volatile uint32_t step_low_started;
    volatile uint8_t fault;          /* CNC_FAULT_* raised inside the step interrupt. */
    volatile uint32_t fault_detail;  /* One value that helps explain the fault. */
} CNC_RuntimeState;
extern CNC_RuntimeState cnc_runtime;

/* Step-interrupt faults. Each stops the step timer and raises an alarm. */
#define CNC_FAULT_NONE          0U
#define CNC_FAULT_UNDERRUN      1U  /* The next segment was missing or did not continue. */
#define CNC_FAULT_PULSE_ACTIVE  2U  /* A step was due while the last pulse was still high. */
#define CNC_FAULT_LOW_TIME      3U  /* STEP had not been low long enough. Detail: core ticks. */
#define CNC_FAULT_DEADLINE      4U  /* The next step time had already passed. Detail: count. */
#define CNC_FAULT_EMIT          5U  /* Bad direction or position limit on a pulse. */
#define CNC_FAULT_SEQUENCE      6U  /* The event order was wrong. Detail: pending event. */
#define CNC_FAULT_DIRECTION     7U  /* A direction change could not be applied. */
#define CNC_FAULT_INACTIVE      8U  /* A step event arrived with no motion active. */

/** Retain a parsed block without performing motion calculations. */
bool GCODE_QueuePendingCommand(void);

/** Plan pending blocks and run the motion cycle: claim planner blocks, feed
 * the segment queue, and start or finish the Timer2/3 consumer. Call from the
 * main loop after GCODE_Tasks().
 */
void GCODE_ServiceMotion(void);

/** Worst foreground pass time, worst segment build time (both microseconds) and
 * shallowest segment queue seen since the step timer last started. */
void GCODE_MotionStats(uint32_t* loop_us, uint32_t* produce_us, uint32_t* queue_min);

/** 
 * Macro to update a clock counter and toggle a flag when a certain number of ticks is reached
 */

 #define STEPPER_MIN_STEP_LOW_US 5U
 /* Shortest wait the step interrupt can reliably schedule across a segment edge. */
 #define STEPPER_MIN_EVENT_US 40U

 #define PULSE_PERIOD_FROM_US(pulse_us, frequency_hz) \
    ((((uint64_t)(pulse_us) * (uint64_t)(frequency_hz) + 999999ULL) \
      / 1000000ULL) - 1ULL)



/**
 * @brief Service a pending parser-to-planner handoff.
 * @return true for normal handling, including no pending block or a full queue;
 * false in Alarm or for an internal handoff failure.
 * A false result requires recovery; retrying blindly may duplicate an already
 * queued move. Internal handoff failures raise a reset-required alarm.
 */
bool GCODE_ServicePendingMotion(void);
/** Return false if a pending reset or alarm must be handled first. */
bool GCODE_HandleCycleStop(void);
/** Process a cycle-start event without overriding a pending reset or alarm.
 * Restarting unfinished or queued motion is not implemented yet.
 */
bool GCODE_HandleCycleStart(void);

//runtime.c declerations
void CNC_ExecuteSet(uint8_t);
uint8_t CNC_ExecuteTake(uint8_t);
/** Record why the step interrupt stopped (only the first fault is kept) and
 * raise a reset-required alarm. Safe to call from an interrupt. */
void CNC_StepFault(uint8_t code, uint32_t detail);
/** Condition axis-indexed high input levels using the published $5/$21 settings.
 * Called by the core-timer callback; it does not implement E-stop or soft limits.
 */
void CNC_SampleLimits(uint32_t high_inputs);
void GCODE_StopMotion(void);

#endif // GLOBALS_H