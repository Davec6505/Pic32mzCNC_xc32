#include "gcode_parser.h"
#include "motion/planner.h"
#include <math.h>


// motion flags
#define GCODE_MOTION_PENDING bit(0)
#define GCODE_MOTION_ACCEPTED bit(1)
#define GCODE_MOTION_REJECTED bit(2)

#define GCODE_SETTINGS_PENDING      bit(0)
#define GCODE_RESTORE_RESET_PENDING bit(1)
#define GCODE_HARD_LIMIT_PENDING    bit(2)

// G-code parser state groups
#define GCODE_GROUP_MOTION   bit(0)
#define GCODE_GROUP_UNITS    bit(1)
#define GCODE_GROUP_DISTANCE bit(2)
#define GCODE_GROUP_PLANE    bit(3)
#define GCODE_GROUP_WCS      bit(4)
#define GCODE_GROUP_NONMODAL bit(5)
#define GCODE_GROUP_FEED_MODE bit(6)
#define GCODE_GROUP_ARC_DISTANCE bit(7)
#define GCODE_GROUP_CUTTER_COMP bit(8)
#define GCODE_GROUP_PATH_CONTROL bit(9)
#define GCODE_GROUP_SPINDLE bit(10)
#define GCODE_GROUP_COOLANT bit(11)
#define GCODE_GROUP_PROGRAM_FLOW bit(12)
#define GCODE_GROUP_TOOL_LENGTH bit(13)
#define GCODE_WORD_FEED      bit(AXIS_COUNT)
#define GCODE_WORD_LINE      bit((AXIS_COUNT + 1U))
#define GCODE_WORD_TOOL      bit((AXIS_COUNT + 2U))
#define GCODE_WORD_SPINDLE   bit((AXIS_COUNT + 3U))
#define GCODE_WORD_P         bit((AXIS_COUNT + 4U))
#define GCODE_WORD_I         bit((AXIS_COUNT + 5U))
#define GCODE_WORD_J         bit((AXIS_COUNT + 6U))
#define GCODE_WORD_K         bit((AXIS_COUNT + 7U))
#define GCODE_WORD_R         bit((AXIS_COUNT + 8U))
#define GCODE_WORD_L         bit((AXIS_COUNT + 9U))
#define GCODE_ARC_WORDS      (GCODE_WORD_I | GCODE_WORD_J | GCODE_WORD_K | GCODE_WORD_R)
#define GCODE_AXIS_WORDS     (bit(AXIS_X) | bit(AXIS_Y) | bit(AXIS_Z) | bit(AXIS_A))
#define MM_PER_INCH 25.4f

static const GCODE_ParserState initial_parser_state = {
    .motion = 0,
    .tool_length_mode = G49,
    .wcs = 0,
    .plane = 17,
    .units = 21,
    .distance = 90,
    .feed_mode = G94,
    .spindle = M5,
    .coolant = 0,
    .tool = 0,
    .feed_rate = 0.0f,
    .spindle_speed = 0.0f
};

/**
 * @brief Current motion block holding latest moves
 */
static gcode_motion_block pending_motion_block;
static uint8_t motion_block_flags;
static const char* pending_motion_error_response;


static gcode_command_fifo gc;
static char parser_state_response[256];
static char status_response[512];
static char fault_message[64];
static bool skip_lf;
static bool announce_rx_alarm;
static const char* pending_response;
static uint8_t protocol_flags;
static GCODE_ParserState parser_state;
static float check_position[AXIS_COUNT];

static bool GCODE_HardLimitActive(void)
{
    return bit_atomic_istrue(cnc_runtime.limit_config, LIMIT_CONFIG_HARD) &&
           bit_atomic_istrue(cnc_runtime.limit_state, LIMIT_AXIS_MASK);
}

static const char* parse_gcode_line(const char* line,
                                    gcode_motion_block* destination,
                                    bool jog);


static const char* machine_state_name(void)
{
    switch (cnc_runtime.state) {
        case STATE_CYCLE:      return "Run";
        case STATE_HOLD:       return bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE)
                                   ? "Hold:0" : "Hold:1";
        case STATE_HOMING:     return "Home";
        case STATE_ALARM:      return "Alarm";
        case STATE_CHECK_MODE: return "Check";
        case STATE_JOG:        return "Jog";
        default:               return "Idle";
    }
}

static const char* commit_gcode_block(const gcode_motion_block* block)
{
    if (bit_istrue(block->flags, GCODE_JOG_ACTION) ||
        block->system_command != GCODE_SYSTEM_NONE)
        return GRBL_OK;
    parser_state = block->modal;
    if (bit_istrue(block->flags, GCODE_PROGRAM_FLOW_ACTION) &&
        (block->program_flow == M2 || block->program_flow == M30)) {
        parser_state.motion = G1;
        parser_state.plane = G17;
        parser_state.distance = G90;
        parser_state.feed_mode = G94;
        parser_state.wcs = 0U;
        parser_state.spindle = M5;
        parser_state.coolant = 0U;
        return cnc_runtime.state == STATE_CHECK_MODE ? GRBL_MSG_PROGRAM_END : GRBL_OK;
    }
    return GRBL_OK;
}


int16_t GCODE_CurrentMotionBlock(gcode_motion_block* destination){
    // If the destination is NULL, or there is no pending motion, or the motion has already been accepted, return -1.
    if(destination == NULL ||
       bit_isfalse(motion_block_flags, GCODE_MOTION_PENDING) ||
       bit_istrue(motion_block_flags, GCODE_MOTION_ACCEPTED) ||
       bit_istrue(motion_block_flags, GCODE_MOTION_REJECTED))
        return -1;

    *destination = pending_motion_block;
    return 0;
}

bool GCODE_MotionBlockAccepted(void)
{
   // If there is no pending motion or it has already been accepted, return false.
   if (bit_isfalse(motion_block_flags, GCODE_MOTION_PENDING) ||
       bit_istrue(motion_block_flags, GCODE_MOTION_ACCEPTED) ||
       bit_istrue(motion_block_flags, GCODE_MOTION_REJECTED))
       return false;

   bit_true(motion_block_flags, GCODE_MOTION_ACCEPTED);
    return true;
}

bool GCODE_MotionBlockRejected(const char* response)
{
    if (response == NULL ||
        bit_isfalse(motion_block_flags, GCODE_MOTION_PENDING) ||
        bit_istrue(motion_block_flags, GCODE_MOTION_ACCEPTED) ||
        bit_istrue(motion_block_flags, GCODE_MOTION_REJECTED))
        return false;

    pending_motion_error_response = response;
    bit_true(motion_block_flags, GCODE_MOTION_REJECTED);
    return true;
}


/**
 * @brief Format the current G-code parser state into a response string.
 * @return Pointer to the formatted response string.
 */
static const char* format_gcode_parser_state(void)
{
    char motion[12];
    float report_feed = parser_state.feed_rate;
    int length;

    if (SETTINGS_GetCurrent()->report_inches && parser_state.feed_mode == G94)
        report_feed /= MM_PER_INCH;
    if (parser_state.motion >= G38_2 && parser_state.motion <= G38_5)
        length = snprintf(motion, sizeof(motion), "38.%u",
                          (unsigned int)(parser_state.motion - 380U));
    else
        length = snprintf(motion, sizeof(motion), "%u",
                          (unsigned int)parser_state.motion);
    if (length < 0 || (size_t)length >= sizeof(motion))
        return GRBL_MSG_PARSER_ERROR;

    length = snprintf(parser_state_response, sizeof(parser_state_response),
        "[GC:G%s G%u G%u G%u G%u G%u M%u%s%s T%u F%.3f S%.3f]\r\nok\r\n",
        motion, (unsigned int)parser_state.wcs + 54U,
        (unsigned int)parser_state.plane,
        (unsigned int)parser_state.units,
        (unsigned int)parser_state.distance,
        (unsigned int)parser_state.feed_mode,
        (unsigned int)parser_state.spindle,
        bit_istrue(parser_state.coolant, GCODE_COOLANT_MIST) ? " M7" : "",
        bit_istrue(parser_state.coolant, GCODE_COOLANT_FLOOD) ? " M8" :
            (bit_istrue(parser_state.coolant, GCODE_COOLANT_MIST) ? "" : " M9"),
        (unsigned int)parser_state.tool,
        (double)report_feed,
        (double)parser_state.spindle_speed);
    if (length < 0 || (size_t)length >= sizeof(parser_state_response))
        return GRBL_MSG_PARSER_ERROR;

    return parser_state_response;
}


bool GCODE_GetMachinePosition(float position[AXIS_COUNT])
{
    if(position == NULL)
        return false;

    const CNC_Settings* settings = SETTINGS_GetCurrent();
    int32_t steps[AXIS_COUNT];
    uint32_t interrupt_state = __builtin_disable_interrupts();
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        steps[axis] = cnc_runtime.position_steps[axis];
    __builtin_mtc0(12, 0, interrupt_state);

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        float steps_per_mm = settings->steps_per_mm[axis];
        if (!isfinite(steps_per_mm) || steps_per_mm <= 0.0f)
            return false;

        position[axis] = (float)steps[axis] / steps_per_mm;
        if (!isfinite(position[axis]))
            return false;
    }
    return true;
}

/**
 * @brief Get the current work offset in user units.
 * @param offset Array to store the work offset.
 * @return true if the offset was successfully retrieved, false otherwise.
 */
static bool get_work_offset(uint8_t wcs_number,float offset[AXIS_COUNT])
{
    // work coordinate system offset (G54-G59)
    float wcs[AXIS_COUNT];
    // g92 offset (G92 work offset)
    float g92[AXIS_COUNT];

    if (!SETTINGS_GetWorkCoordinateSystem(wcs_number,
            &wcs[0], &wcs[1], &wcs[2], &wcs[3]))
        return false;

    SETTINGS_GetG92Offset(&g92[0], &g92[1], &g92[2], &g92[3]);

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        offset[axis] = wcs[axis] + g92[axis];
        if (!isfinite(offset[axis]))
            return false;
    }
    offset[AXIS_Z] += SETTINGS_GetToolLengthOffset();
    return isfinite(offset[AXIS_Z]);
}

/**
 * @brief Convert a four-axis value to the configured reporting units.
 */
static void convert_report_units(float values[AXIS_COUNT])
{
    if (!SETTINGS_GetCurrent()->report_inches)
        return;

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        if (axis == AXIS_A && A_AXIS_ROTARY)
            continue;

        values[axis] /= MM_PER_INCH;
    }
}

static bool append_parameter_vector(char* buffer, size_t capacity, size_t* used,
                                    const char* name, float values[AXIS_COUNT],
                                    int precision, bool probe)
{
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        if (!isfinite(values[axis]))
            return false;
    }

    convert_report_units(values);
    int length = snprintf(buffer + *used, capacity - *used,
        "[%s:%.*f,%.*f,%.*f,%.*f%s]\r\n", name,
        precision, (double)values[AXIS_X], precision, (double)values[AXIS_Y],
        precision, (double)values[AXIS_Z], precision, (double)values[AXIS_A],
        probe ? ":0" : "");
    if (length < 0 || (size_t)length >= capacity - *used)
        return false;
    *used += (size_t)length;
    return true;
}

static const char* format_parameter_report(void)
{
    static char response[2048];
    const CNC_Settings* settings = SETTINGS_GetCurrent();
    int precision = settings->report_inches ? 4 : 3;
    size_t used = 0;
    float values[AXIS_COUNT];
    char name[12];

    for (uint8_t wcs = 0; wcs < WCS_COUNT; wcs++) {
        if (!SETTINGS_GetWorkCoordinateSystem(wcs, &values[AXIS_X], &values[AXIS_Y],
                                            &values[AXIS_Z], &values[AXIS_A]))
            return GRBL_MSG_PARAMETERS_ERROR;
        int length = snprintf(name, sizeof(name), "G%u", (unsigned int)wcs + G54);
        if (length < 0 || (size_t)length >= sizeof(name) ||
            !append_parameter_vector(response, sizeof(response), &used,
                                    name, values, precision, false))
            return GRBL_MSG_PARAMETERS_ERROR;
    }

    SETTINGS_GetG28Position(values);
    if (!append_parameter_vector(response, sizeof(response), &used,
                                "G28", values, precision, false))
        return GRBL_MSG_PARAMETERS_ERROR;
    SETTINGS_GetG30Position(values);
    if (!append_parameter_vector(response, sizeof(response), &used,
                                "G30", values, precision, false))
        return GRBL_MSG_PARAMETERS_ERROR;
    SETTINGS_GetG92Offset(&values[AXIS_X], &values[AXIS_Y],
                        &values[AXIS_Z], &values[AXIS_A]);
    if (!append_parameter_vector(response, sizeof(response), &used,
                                "G92", values, precision, false))
        return GRBL_MSG_PARAMETERS_ERROR;

    float tool_offset = SETTINGS_GetToolLengthOffset();
    if (!isfinite(tool_offset))
        return GRBL_MSG_PARAMETERS_ERROR;
    if (settings->report_inches)
        tool_offset /= MM_PER_INCH;
    int length = snprintf(response + used, sizeof(response) - used,
                        "[TLO:%.*f]\r\n", precision, (double)tool_offset);
    if (length < 0 || (size_t)length >= sizeof(response) - used)
        return GRBL_MSG_PARAMETERS_ERROR;
    used += (size_t)length;

    /* No probing is implemented; report GRBL's initial unsuccessful result. */
    memset(values, 0, sizeof(values));
    if (!append_parameter_vector(response, sizeof(response), &used,
                                "PRB", values, precision, true))
        return GRBL_MSG_PARAMETERS_ERROR;

    length = snprintf(response + used, sizeof(response) - used, "%s", GRBL_OK);
    if (length < 0 || (size_t)length >= sizeof(response) - used)
        return GRBL_MSG_PARAMETERS_ERROR;
    return response;
}


/**
 * @brief Format the current status report into a response string.
 * @return Pointer to the formatted status report string.
 */
static const char* format_status_report(void)
{
    const CNC_Settings* settings = SETTINGS_GetCurrent();
    float position[AXIS_COUNT];
    float offset[AXIS_COUNT];
    char buffer_state[32] = "";
    bool machine_position =
        bit_istrue(settings->status_report_mask, STATUS_REPORT_MPOS);
    int precision = settings->report_inches ? 4 : 3;
    int length;

    if (!GCODE_GetMachinePosition(position) || !get_work_offset(parser_state.wcs, offset))
        return GRBL_MSG_STATUS_ERROR;

    convert_report_units(position);
    convert_report_units(offset);
    if (!machine_position) {
        for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
            position[axis] -= offset[axis];
            if (!isfinite(position[axis]))
                return GRBL_MSG_STATUS_ERROR;
        }
    }

    if (bit_istrue(settings->status_report_mask, STATUS_REPORT_BUFFER)) {
        unsigned int used = planner_buffer_count();
        if (used > PLANNER_BUFFER_SIZE)
            return GRBL_MSG_STATUS_ERROR;

        length = snprintf(buffer_state, sizeof(buffer_state), "|Bf:%u,%u",
                        PLANNER_BUFFER_SIZE - used,
                        (unsigned int)UART4_ReadFree());
        if (length < 0 || (size_t)length >= sizeof(buffer_state))
            return GRBL_MSG_STATUS_ERROR;
    }

    length = snprintf(status_response, sizeof(status_response),
        "<%s|%s:%.*f,%.*f,%.*f,%.*f|WCO:%.*f,%.*f,%.*f,%.*f%s>\r\n",
        machine_state_name(), machine_position ? "MPos" : "WPos",
        precision, (double)position[0], precision, (double)position[1],
        precision, (double)position[2], precision, (double)position[3],
        precision, (double)offset[0], precision, (double)offset[1],
        precision, (double)offset[2], precision, (double)offset[3],
        buffer_state);
    if (length < 0 || (size_t)length >= sizeof(status_response))
        return GRBL_MSG_STATUS_ERROR;

    return status_response;
}

bool GCODE_SynchronizePlanner(void)
{
    float machine_position[AXIS_COUNT];

    if (!GCODE_GetMachinePosition(machine_position))
        return false;

    return planner_buffer_init(machine_position);
}

/**
 * @brief Discard any received data from the UART buffer.
 */
static void discard_received(void)
{
    int available = UART4_ReadAvailable();
    while (available-- > 0) {
        if (UART4_ReadByte() < 0)
            break;
    }
}

/**
 * @brief Reset the G-code parser state to its initial state.
 */
static void reset_parser_state(void)
{
    memcpy(&parser_state, &initial_parser_state, sizeof(parser_state));
}

/**
 * @brief Reset the G-code command FIFO to its initial state.
 */
static void reset_command_fifo(void)
{
    memset(&gc, 0, sizeof(gc));
    skip_lf = false;
}

static void lock_for_reset(void)
{
    cnc_runtime.state = STATE_ALARM;
    bit_true(cnc_runtime.alarm_flags, ALARM_RESET_REQUIRED);
    CNC_ExecuteTake((uint8_t)~(EXEC_ALARM | EXEC_HARD_LIMIT));
}

#if defined(__XC32)
/* Firmware diagnostic: the caller, state and events of the most recent alarm. */
static char alarm_trace[80];
static char alarm_report[192];
#endif

void GCODE_EnterCriticalAlarm(void)
{
#if defined(__XC32)
    (void)snprintf(alarm_trace, sizeof(alarm_trace),
                   "[MSG:Alarm site 0x%08lX state %u exec 0x%02X fault %u]\r\n",
                   (unsigned long)__builtin_return_address(0),
                   (unsigned int)cnc_runtime.state,
                   (unsigned int)cnc_runtime.execute,
                   (unsigned int)cnc_runtime.fault);
    if (pending_response == NULL)
        pending_response = alarm_trace;
#endif
    GCODE_StopMotion();
    lock_for_reset();
    reset_command_fifo();
    bit_false(protocol_flags, GCODE_SETTINGS_PENDING | GCODE_RESTORE_RESET_PENDING);
    discard_received();
    bit_false(motion_block_flags, GCODE_MOTION_ACCEPTED);
    bit_false(motion_block_flags, GCODE_MOTION_PENDING);
    bit_false(motion_block_flags, GCODE_MOTION_REJECTED);
    pending_motion_error_response = NULL;
}

void GCODE_ReportPlannerFault(void)
{
    GCODE_EnterCriticalAlarm();
    pending_response = GRBL_MSG_PLANNER_ERROR;
}

void GCODE_ReportAlarm(const char* message)
{
    GCODE_EnterCriticalAlarm();
    pending_response = message;
}

/**
 * @brief Reset the G-code protocol state to its initial state.
 * @param report_banner Whether to report the GRBL banner after reset.
 */
static void reset_protocol(bool report_banner)
{
    reset_command_fifo();
    announce_rx_alarm = false;
    protocol_flags = 0;
    pending_response = report_banner ? GRBL_BANNER : NULL;
    cnc_runtime.state = STATE_IDLE;
    cnc_runtime.suspend = 0U;
    CNC_ExecuteTake((uint8_t)~(EXEC_ALARM | EXEC_HARD_LIMIT));
    cnc_runtime.alarm_flags = 0;
    cnc_runtime.fault = CNC_FAULT_NONE;
    reset_parser_state();
    (void)UART4_RX_ErrorsGetAndClear();
    discard_received();
    SETTINGS_SetG92Offset(0.0f, 0.0f, 0.0f, 0.0f);
    bit_false(motion_block_flags, GCODE_MOTION_PENDING);
    bit_false(motion_block_flags, GCODE_MOTION_ACCEPTED);
    bit_false(motion_block_flags, GCODE_MOTION_REJECTED);
    pending_motion_error_response = NULL;

}

void GCODE_Initialize(void)
{
    UART_Initialize();
    reset_protocol(true);

    (void)SETTINGS_Initialize();
}

bool GCODE_HasAlarm(void)
{
    return cnc_runtime.state == STATE_ALARM || UART4_RX_ErrorsGet() != 0U;
}


/**
 * @brief Parse a G-code setting command.
 * @param command The G-code command string.
 * @param response Pointer to the response string to be filled.
 * @return true if the command was successfully parsed, false otherwise.
 */
static bool parse_setting(const char* command, const char** response)
{
    char* end;
    char* value_start;
    unsigned long parameter;
    float value;
    CNC_Settings candidate;

    errno = 0;
    parameter = strtoul(command + 1, &end, 10);
    if (errno == ERANGE || parameter > UINT32_MAX || *end != '=') {
        *response = GRBL_ERROR_INVALID;
        return true;
    }

    errno = 0;
    value_start = end + 1;
    value = strtof(value_start, &end);
    if (errno == ERANGE || end == value_start || *end != '\0') {
        *response = GRBL_ERROR_INVALID;
        return true;
    }

    memcpy(&candidate, SETTINGS_GetCurrent(), sizeof(candidate));
    if (!SETTINGS_SetValue(&candidate, (uint32_t)parameter, value)) {
        *response = GRBL_ERROR_INVALID;
        return true;
    }
    if (!SETTINGS_Commit(&candidate)) {
        *response = bit_istrue(cnc_runtime.settings_flags, SETTINGS_TIMER_FAULT)
            ? GRBL_MSG_TIMER_ERROR GRBL_ERROR_INVALID : GRBL_MSG_SETTINGS_ERROR;
        return true;
    }

    *response = GRBL_OK;
    return true;
}


/**
 * @brief Process a system command.
 * @param command The system command string.
 * @return Pointer to the response string.
 */
static const char* process_system_command(const char* command)
{
    if (strcmp(command, "$I") == 0)
        return GRBL_BUILD_INFO;
#if defined(__XC32)
    if (strcmp(command, "$A") == 0) {
        /* Not GRBL: report the most recent alarm's caller, even after a reset. */
        uint32_t loop_us;
        uint32_t produce_us;
        uint32_t queue_min;
        GCODE_MotionStats(&loop_us, &produce_us, &queue_min);
        (void)snprintf(alarm_report, sizeof(alarm_report),
                       "%s[MSG:Worst loop %lu us, segment build %lu us, min queue %lu]\r\nok\r\n",
                       alarm_trace[0] != '\0' ? alarm_trace : "[MSG:No alarm recorded]\r\n",
                       (unsigned long)loop_us, (unsigned long)produce_us,
                       (unsigned long)(queue_min == UINT32_MAX ? 0U : queue_min));
        return alarm_report;
    }
#endif
    if (strcmp(command, "$G") == 0)
        return format_gcode_parser_state();
    if (strcmp(command, "$#") == 0)
        return format_parameter_report();
    if (strcmp(command, "$") == 0)
        return GRBL_HELP;

    if (strcmp(command, "$H") == 0) {
        gcode_motion_block block = {0};
        if (cnc_runtime.state == STATE_ALARM &&
            bit_istrue(cnc_runtime.alarm_flags, ALARM_RESET_REQUIRED))
            return GRBL_ERROR_ALARM;
        if (cnc_runtime.state != STATE_IDLE && cnc_runtime.state != STATE_ALARM)
            return GRBL_ERROR_IDLE;
        if (SETTINGS_GetCurrent()->homing_enable == 0U)
            return GRBL_ERROR_HOMING_DISABLED;
        if (planner_buffer_count() != 0U)
            return GRBL_ERROR_IDLE;
        block.modal = parser_state;
        block.system_command = GCODE_SYSTEM_HOME;
        memcpy(block.source, command, strlen(command) + 1U);
        pending_motion_block = block;
        pending_motion_error_response = NULL;
        bit_true(motion_block_flags, GCODE_MOTION_PENDING);
        return NULL;
    }

    if (strcmp(command, "$X") == 0) {
        if (GCODE_HardLimitActive())
            return GRBL_ERROR_ALARM;
        if (cnc_runtime.state != STATE_ALARM)
            return GRBL_OK;
        if (bit_istrue(cnc_runtime.alarm_flags, ALARM_RESET_REQUIRED))
            return GRBL_ERROR_ALARM;
        if (!GCODE_SynchronizePlanner()) {
            lock_for_reset();
            return GRBL_ERROR_ALARM;
        }
        cnc_runtime.state = STATE_IDLE;
        return GRBL_MSG_UNLOCKED;
    }

    if (strcmp(command, "$C") == 0) {
        if (cnc_runtime.state == STATE_CHECK_MODE) {
            reset_parser_state();
            cnc_runtime.state = STATE_IDLE;
            return GRBL_MSG_CHECK_DISABLED;
        }
        if (cnc_runtime.state != STATE_IDLE || planner_buffer_count() != 0U)
            return GRBL_ERROR_IDLE;

        if (!GCODE_GetMachinePosition(check_position))
            return GRBL_MSG_PARSER_ERROR;
        cnc_runtime.state = STATE_CHECK_MODE;
        return GRBL_MSG_CHECK_ENABLED;
    }

    if (strncmp(command, "$RST=", 5) == 0) {
        SETTINGS_RESTORE_GROUP group;
        if (cnc_runtime.state == STATE_ALARM &&
            bit_istrue(cnc_runtime.alarm_flags, ALARM_RESET_REQUIRED))
            return GRBL_ERROR_ALARM;
        if (command[5] == '\0' || command[6] != '\0')
            return GRBL_ERROR_INVALID;
        switch (command[5]) {
            case '$': group = SETTINGS_RESTORE_SETTINGS; break;
            case '#': group = SETTINGS_RESTORE_PARAMETERS; break;
            case '*': group = SETTINGS_RESTORE_ALL; break;
            default: return GRBL_ERROR_INVALID;
        }
        if (cnc_runtime.state != STATE_IDLE && cnc_runtime.state != STATE_ALARM)
            return GRBL_ERROR_IDLE;
        if (!SETTINGS_RestoreGroup(group))
            return GRBL_MSG_SETTINGS_ERROR;
        bit_true(protocol_flags, GCODE_RESTORE_RESET_PENDING);
        return GRBL_MSG_RESTORE;
    }
    /* Settings can be read and changed during an alarm, as in GRBL; jogging cannot. */
    if (strncmp(command, "$J=", 3) == 0) {
        gcode_motion_block block;
        const char* error;
        if (cnc_runtime.state == STATE_ALARM)
            return GRBL_ERROR_ALARM;
        if (cnc_runtime.state != STATE_IDLE && cnc_runtime.state != STATE_JOG)
            return GRBL_ERROR_IDLE;
        error = parse_gcode_line(command + 3, &block, true);
        if (error != NULL)
            return error;
        memcpy(block.source, command, strlen(command) + 1U);
        pending_motion_block = block;
        pending_motion_error_response = NULL;
        bit_true(motion_block_flags, GCODE_MOTION_PENDING);
        return NULL;
    }
    if (strcmp(command, "$$") == 0) {
        bit_true(protocol_flags, GCODE_SETTINGS_PENDING);
        return NULL;
    }

    if (command[1] >= '0' && command[1] <= '9') {
        const char* response;
        if (cnc_runtime.state != STATE_IDLE && cnc_runtime.state != STATE_ALARM)
            return GRBL_ERROR_IDLE;
        (void)parse_setting(command, &response);
        return response;
    }
    return GRBL_ERROR_UNSUPPORTED;
}

/**
 * @brief Normalize a G-code command line by removing comments and converting to uppercase.
 * @param command Pointer to the G-code command structure.
 * @param normalized Buffer to store the normalized line.
 * @return true if the line was successfully normalized, false otherwise.
 */
static bool normalize_line(const gcode_command* command,char normalized[GCODE_LINE_SIZE])
{
    size_t written = 0;
    bool comment = false;

    for (size_t i = 0; i < command->length; i++) {
        char c = command->line[i];

        if (comment) {
            if (c == '(')
                return false;
            if (c == ')')
                comment = false;
            continue;
        }
        if (c == ';')
            break;
        if (c == '(') {
            comment = true;
            continue;
        }
        if (c == ')')
            return false;
        if (c == ' ' || c == '\t')
            continue;
        if (c >= 'a' && c <= 'z')
            c = (char)(c - 'a' + 'A');
        normalized[written++] = c;
    }

    if (comment)
        return false;
    normalized[written] = '\0';
    return true;
}

/**
 * @brief Read a floating-point number from a G-code line.
 * @param input Pointer to the input string pointer.
 * @param value Pointer to store the parsed floating-point number.
 * @return true if a valid number was read, false otherwise.
 */
static bool read_gcode_number(const char** input, float* value)
{
    const char* start = *input;
    const char* cursor = start;
    char* end;
    char number[GCODE_LINE_SIZE];
    bool digit = false;
    bool decimal = false;

    if (*cursor == '+' || *cursor == '-')
        cursor++;
    while ((*cursor >= '0' && *cursor <= '9') || *cursor == '.') {
        if (*cursor == '.') {
            if (decimal)
                return false;
            decimal = true;
        } else {
            digit = true;
        }
        cursor++;
    }
    if (!digit)
        return false;

    size_t length = (size_t)(cursor - start);
    if (length >= sizeof(number))
        return false;
    memcpy(number, start, length);
    number[length] = '\0';
    errno = 0;
    *value = strtof(number, &end);
    if (errno == ERANGE || *end != '\0' || !isfinite(*value))
        return false;
    *input = cursor;
    return true;
}

/**
 * @brief Helper function to parse a G-code line into a motion block.
 * @param line Pointer to the G-code line string.
 * @param destination Pointer to the motion block structure to be filled.
 * @return NULL if parsing is successful, otherwise an error string.
 */
static const char* parse_gcode_line(const char* line, gcode_motion_block* destination,
                                    bool jog){
float feed = 0.0f;
unsigned int words = 0U;
unsigned int groups = 0U;
    gcode_motion_block block = {0};
    block.modal = parser_state;
    size_t source_length = strlen(line);
    if (source_length >= sizeof(block.source))
        return GRBL_ERROR_LINE_LONG;
    memcpy(block.source, line, source_length + 1U);
    if (jog) {
        block.modal.motion = G1;
        block.modal.feed_mode = G94;
        bit_true(block.flags, GCODE_JOG_ACTION);
    }

       while (*line != '\0') {
        char letter = *line++;
        const char* number_start = line;
        float value;
        unsigned int mask;

        if (letter < 'A' || letter > 'Z')
            return GRBL_ERROR_EXPECTED_LETTER;
        if (!read_gcode_number(&line, &value))
            return GRBL_ERROR_BAD_NUMBER;

        if (letter == 'G') {
            const char* decimal = number_start;
            uint16_t code = 0U;
            while (decimal < line && *decimal != '.')
                decimal++;
            if (decimal < line) {
                decimal++;
                if (decimal < line && *decimal != '0') {
                    if (*decimal == '1' && value == 91.1f) code = G91_1;
                    else if (*decimal == '1' && value == 28.1f) code = G28_1;
                    else if (*decimal == '1' && value == 30.1f) code = G30_1;
                    else if (*decimal == '1' && value == 92.1f) code = G92_1;
                    else if (*decimal == '1' && value == 43.1f) code = G43_1;
                    else if (*decimal == '2' && value == 38.2f) code = G38_2;
                    else if (*decimal == '3' && value == 38.3f) code = G38_3;
                    else if (*decimal == '4' && value == 38.4f) code = G38_4;
                    else if (*decimal == '5' && value == 38.5f) code = G38_5;
                    else return GRBL_ERROR_UNSUPPORTED;
                    decimal++;
                }
                for (; decimal < line; decimal++) {
                    if (*decimal != '0')
                        return GRBL_ERROR_UNSUPPORTED;
                }
            }
            if (code == 0U) {
                if (value < 0.0f || value > UINT8_MAX)
                    return GRBL_ERROR_UNSUPPORTED;
                code = (uint16_t)value;
            }
            switch (code) {
                case G91_1:
                    mask = GCODE_GROUP_ARC_DISTANCE;
                    break;
                case G0: case G1: case G2: case G3: case G80:
                case G38_2: case G38_3: case G38_4: case G38_5:
                    mask = GCODE_GROUP_MOTION;
                    block.modal.motion = code;
                    break;
                case G43_1: case G49:
                    mask = GCODE_GROUP_TOOL_LENGTH;
                    block.tool_length_command = code;
                    block.modal.tool_length_mode = code;
                    break;
                case G10: case G28: case G28_1: case G30: case G30_1:
                case G92: case G92_1:
                    mask = GCODE_GROUP_NONMODAL;
                    block.nonmodal_command = code;
                    break;
                case G20: case G21:
                    mask = GCODE_GROUP_UNITS;
                    block.modal.units = (uint8_t)code;
                    break;
                case G90: case G91:
                    mask = GCODE_GROUP_DISTANCE;
                    block.modal.distance = (uint8_t)code;
                    break;
                case G93: case G94:
                    mask = GCODE_GROUP_FEED_MODE;
                    block.modal.feed_mode = (uint8_t)code;
                    break;
                case G17: case G18: case G19:
                    mask = GCODE_GROUP_PLANE;
                    block.modal.plane = (uint8_t)code;
                    break;
                case G53:
                    mask = GCODE_GROUP_NONMODAL;
                    bit_true(block.flags, GCODE_MACHINE_COORDINATES);
                    break;
                case G4:
                    mask = GCODE_GROUP_NONMODAL;
                    bit_true(block.flags, GCODE_DWELL_ACTION);
                    break;
                case G40:
                    mask = GCODE_GROUP_CUTTER_COMP;
                    break;
                case G61:
                    mask = GCODE_GROUP_PATH_CONTROL;
                    break;
                case G54: case G55: case G56: case G57: case G58: case G59:
                    mask = GCODE_GROUP_WCS;
                    block.modal.wcs = (uint8_t)(code - G54);
                    break;
                default:
                    return GRBL_ERROR_UNSUPPORTED;
            }
            if (bit_istrue(groups, mask))
                return GRBL_ERROR_MODAL_GROUP;
            bit_true(groups, mask);
            continue;
        }

        if (letter == 'M') {
            const char* decimal = number_start;
            while (decimal < line && *decimal != '.')
                decimal++;
            if (decimal < line) {
                for (decimal++; decimal < line; decimal++) {
                    if (*decimal != '0')
                        return GRBL_ERROR_UNSUPPORTED;
                }
            }
            if (value < 0.0f || value > UINT8_MAX)
                return GRBL_ERROR_UNSUPPORTED;
            switch ((uint8_t)value) {
                case M0: case M1: case M2: case M30:
                    mask = GCODE_GROUP_PROGRAM_FLOW;
                    if (value != M1) {
                        block.program_flow = (uint8_t)value;
                        bit_true(block.flags, GCODE_PROGRAM_FLOW_ACTION);
                    }
                    break;
                case M3: case M4: case M5:
                    mask = GCODE_GROUP_SPINDLE;
                    block.modal.spindle = (uint8_t)value;
                    bit_true(block.flags, GCODE_SPINDLE_ACTION);
                    break;
                case M7:
                    mask = GCODE_GROUP_COOLANT;
                    bit_true(block.modal.coolant, GCODE_COOLANT_MIST);
                    bit_true(block.flags, GCODE_COOLANT_ACTION);
                    break;
                case M8: case M9:
                    mask = GCODE_GROUP_COOLANT;
                    if (value == M8)
                        bit_true(block.modal.coolant, GCODE_COOLANT_FLOOD);
                    else
                        bit_false(block.modal.coolant, GCODE_COOLANT_MIST | GCODE_COOLANT_FLOOD);
                    bit_true(block.flags, GCODE_COOLANT_ACTION);
                    break;
                default:
                    return GRBL_ERROR_UNSUPPORTED;
            }
            if (bit_istrue(groups, mask))
                return GRBL_ERROR_MODAL_GROUP;
            bit_true(groups, mask);
            continue;
        }

        if (letter == 'S') {
            if (bit_istrue(words, GCODE_WORD_SPINDLE))
                return GRBL_ERROR_WORD_REPEATED;
            bit_true(words, GCODE_WORD_SPINDLE);
            if (value < 0.0f)
                return GRBL_ERROR_NEGATIVE;
            block.modal.spindle_speed = value;
            bit_true(block.flags, GCODE_SPINDLE_ACTION);
            continue;
        }

        if (letter == 'P') {
            if (bit_istrue(words, GCODE_WORD_P))
                return GRBL_ERROR_WORD_REPEATED;
            bit_true(words, GCODE_WORD_P);
            if (value < 0.0f)
                return GRBL_ERROR_NEGATIVE;
            block.dwell_seconds = value;
            block.parameter_p = value;
            continue;
        }

        if (letter == 'L') {
            if (bit_istrue(words, GCODE_WORD_L))
                return GRBL_ERROR_WORD_REPEATED;
            bit_true(words, GCODE_WORD_L);
            if (value < 0.0f || value != truncf(value))
                return GRBL_ERROR_INTEGER;
            block.parameter_l = value;
            continue;
        }

        if (letter == 'I' || letter == 'J' || letter == 'K' || letter == 'R') {
            unsigned int axis = letter == 'I' ? AXIS_X :
                (letter == 'J' ? AXIS_Y : AXIS_Z);
            mask = letter == 'I' ? GCODE_WORD_I : letter == 'J' ? GCODE_WORD_J :
                letter == 'K' ? GCODE_WORD_K : GCODE_WORD_R;
            if (bit_istrue(words, mask))
                return GRBL_ERROR_WORD_REPEATED;
            bit_true(words, mask);
            if (letter == 'R') {
                block.arc_radius = value;
                bit_true(block.flags, GCODE_ARC_RADIUS_WORD);
            } else {
                block.arc_offsets[axis] = value;
                bit_true(block.arc_offset_words, bit(axis));
            }
            continue;
        }

        if (letter == 'N' || letter == 'T') {
            mask = letter == 'N' ? GCODE_WORD_LINE : GCODE_WORD_TOOL;
            if (bit_istrue(words, mask))
                return GRBL_ERROR_WORD_REPEATED;
            bit_true(words, mask);
            if (value < 0.0f)
                return GRBL_ERROR_NEGATIVE;
            if (letter == 'N') {
                if (value > GCODE_MAX_LINE_NUMBER)
                    return GRBL_ERROR_LINE_NUMBER;
                block.line_number = (uint32_t)value;
                bit_true(block.flags, GCODE_LINE_NUMBER_PRESENT);
            } else {
                if (value > GCODE_MAX_TOOL_NUMBER)
                    return GRBL_ERROR_TOOL_NUMBER;
                block.modal.tool = (uint8_t)value;
            }
            continue;
        }

        unsigned int axis;
        switch (letter) {
            case 'X': axis = AXIS_X; break;
            case 'Y': axis = AXIS_Y; break;
            case 'Z': axis = AXIS_Z; break;
            case 'A': axis = AXIS_A; break;
            case 'F': axis = AXIS_COUNT; break;
            default: return GRBL_ERROR_UNSUPPORTED;
        }
        
        mask = axis == AXIS_COUNT ? GCODE_WORD_FEED : bit(axis);
        if (bit_istrue(words, mask))
            return GRBL_ERROR_WORD_REPEATED;
        bit_true(words, mask);
        if (axis == AXIS_COUNT) {
            if (value < 0.0f)
                return GRBL_ERROR_NEGATIVE;
            feed = value;
        } else {
            block.axis_values[axis] = value;
        }
    }

      block.axis_words = (uint8_t)(words & GCODE_AXIS_WORDS);
      if (jog) {
          if (bit_istrue(groups, ~(GCODE_GROUP_UNITS | GCODE_GROUP_DISTANCE |
                                   GCODE_GROUP_NONMODAL)) ||
              (bit_istrue(groups, GCODE_GROUP_NONMODAL) &&
               bit_isfalse(block.flags, GCODE_MACHINE_COORDINATES)) ||
              bit_istrue(words, ~(GCODE_AXIS_WORDS | GCODE_WORD_FEED)))
              return GRBL_ERROR_UNSUPPORTED;
          if (block.axis_words == 0U || bit_isfalse(words, GCODE_WORD_FEED))
              return GRBL_ERROR_MISSING_VALUE;
      }
      bool axis_nonmodal = block.nonmodal_command == G10 ||
          block.nonmodal_command == G28 || block.nonmodal_command == G30 ||
          block.nonmodal_command == G92;
      if ((axis_nonmodal || block.tool_length_command != 0U) &&
          (bit_istrue(groups, GCODE_GROUP_MOTION) ||
           (axis_nonmodal && block.tool_length_command != 0U)))
          return GRBL_ERROR_AXIS_CONFLICT;
      if (block.nonmodal_command == G10) {
          if (bit_isfalse(words, GCODE_WORD_L) || bit_isfalse(words, GCODE_WORD_P))
              return GRBL_ERROR_MISSING_VALUE;
          if (block.axis_words == 0U)
              return GRBL_ERROR_NO_AXIS;
          if ((block.parameter_l != 2.0f && block.parameter_l != 20.0f) ||
              block.parameter_p != truncf(block.parameter_p) ||
              block.parameter_p > WCS_COUNT)
              return GRBL_ERROR_UNSUPPORTED;
      } else if (bit_istrue(words, GCODE_WORD_L)) {
          return GRBL_ERROR_UNUSED_WORDS;
      }
      if (block.nonmodal_command == G92 && block.axis_words == 0U)
          return GRBL_ERROR_NO_AXIS;
      if (block.tool_length_command == G43_1 &&
          block.axis_words != bit(AXIS_Z))
          return GRBL_ERROR_TOOL_LENGTH_AXIS;
      if (block.tool_length_command == G49 && block.axis_words != 0U)
          return GRBL_ERROR_AXIS_CONFLICT;
      if (bit_istrue(block.flags, GCODE_DWELL_ACTION)) {
          if (bit_isfalse(words, GCODE_WORD_P))
              return GRBL_ERROR_MISSING_VALUE;
      } else if (bit_istrue(words, GCODE_WORD_P) && block.nonmodal_command != G10) {
          return GRBL_ERROR_UNUSED_WORDS;
      }
      if (bit_istrue(block.flags, GCODE_MACHINE_COORDINATES) &&
          block.modal.motion != G0 && block.modal.motion != G1)
          return GRBL_ERROR_G53_MOTION;
      if (block.modal.motion == G80 && block.axis_words != 0U)
          return GRBL_ERROR_AXIS_WITHOUT_MOTION;
      if (!axis_nonmodal && block.tool_length_command == 0U &&
          (block.modal.motion == G2 || block.modal.motion == G3)) {
          if (block.axis_words != 0U) {
              unsigned int plane_axes = block.modal.plane == G17 ?
                  (bit(AXIS_X) | bit(AXIS_Y)) : block.modal.plane == G18 ?
                  (bit(AXIS_Z) | bit(AXIS_X)) : (bit(AXIS_Y) | bit(AXIS_Z));
              if (bit_isfalse(block.axis_words, plane_axes))
                  return GRBL_ERROR_ARC_PLANE_AXIS;
              if (bit_istrue(block.flags, GCODE_ARC_RADIUS_WORD)) {
                  if (block.arc_offset_words != 0U)
                      return GRBL_ERROR_UNUSED_WORDS;
              } else {
                  if (bit_isfalse(block.arc_offset_words, plane_axes))
                      return GRBL_ERROR_ARC_OFFSETS;
                  if (bit_istrue(block.arc_offset_words, ~plane_axes))
                      return GRBL_ERROR_UNUSED_WORDS;
              }
          } else if (bit_istrue(groups, GCODE_GROUP_MOTION) ||
                     bit_istrue(words, GCODE_ARC_WORDS)) {
              return GRBL_ERROR_NO_AXIS;
          }
      } else if (bit_istrue(words, GCODE_ARC_WORDS)) {
          return GRBL_ERROR_UNUSED_WORDS;
      }

      if (bit_istrue(words, GCODE_WORD_FEED)) {
          block.modal.feed_rate = block.modal.units == G20 && block.modal.feed_mode == G94 ?
              feed * MM_PER_INCH : feed;
          if (!isfinite(block.modal.feed_rate))
          return GRBL_ERROR_BAD_NUMBER;
      } else if (block.modal.feed_mode == G93 ||
                 block.modal.feed_mode != parser_state.feed_mode) {
          block.modal.feed_rate = 0.0f;
      }
        if (!axis_nonmodal && block.tool_length_command == 0U &&
            (block.modal.motion == G1 || block.modal.motion == G2 || block.modal.motion == G3 ||
             (block.modal.motion >= G38_2 && block.modal.motion <= G38_5)) &&
            (bit_istrue(groups, GCODE_GROUP_MOTION) ||
             bit_istrue(words, GCODE_AXIS_WORDS)) &&
            (block.modal.feed_rate <= 0.0f ||
             (block.modal.feed_mode == G93 && bit_isfalse(words, GCODE_WORD_FEED))))
            return GRBL_ERROR_NO_FEED;
      if (block.modal.motion >= G38_2 && block.modal.motion <= G38_5 &&
          bit_istrue(groups, GCODE_GROUP_MOTION) && block.axis_words == 0U)
          return GRBL_ERROR_NO_AXIS;
            
    *destination = block;
     return NULL;
}

motion_target_result_t GCODE_CalculateMotionTarget(const gcode_motion_block* block,const float start_position[AXIS_COUNT],float target_position[AXIS_COUNT])
{
    float offset[AXIS_COUNT] = {0};
    const CNC_Settings* settings = SETTINGS_GetCurrent();

    memcpy(target_position, start_position, sizeof(float) * AXIS_COUNT);

    //What is the work offset for the current WCS? where is it set?
    if (bit_isfalse(block->flags, GCODE_MACHINE_COORDINATES) &&
        !get_work_offset(block->modal.wcs, offset))
        return MOTION_TARGET_OFFSET_ERROR;

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        //test to see which axis is being specified in this block
        if (bit_isfalse(block->axis_words, bit(axis)))
            continue;

        float value = block->axis_values[axis];
        // 20U = G20, inches mode
        if (block->modal.units == G20 && !(axis == AXIS_A && A_AXIS_ROTARY))
            value *= MM_PER_INCH;
        //
        if (bit_istrue(block->flags, GCODE_MACHINE_COORDINATES))
            target_position[axis] = value;
        else
            target_position[axis] = block->modal.distance == G90 ?
                value + offset[axis] : start_position[axis] + value;

        if (!isfinite(settings->steps_per_mm[axis]) || settings->steps_per_mm[axis] <= 0.0f)
            return MOTION_TARGET_BAD_SETTINGS;

        double steps = (double)target_position[axis] * settings->steps_per_mm[axis];

        if (!isfinite(target_position[axis]) || !isfinite(steps) || steps < INT32_MIN || steps > INT32_MAX)
            return MOTION_TARGET_INVALID;
    }

    return MOTION_TARGET_OK;
}

static const char* check_gcode_line(const char* line, double update_frequency)
{
    gcode_motion_block block;
    (void)update_frequency;

    const char* error = parse_gcode_line(line, &block, false);
    if (error != NULL)
        return error;

    return commit_gcode_block(&block);
}

/**
 * @brief Process a single G-code line.
 * @param command Pointer to the G-code command structure.
 * @return NULL if the line is processed successfully, otherwise an error string.
 */
static const char* process_line(const gcode_command* command, double update_frequency)
{
    char normalized[GCODE_LINE_SIZE];

    if (bit_istrue(command->flags, GCODE_LINE_OVERFLOW))
        return GRBL_ERROR_LINE_LONG;
    if (!normalize_line(command, normalized))
        return GRBL_ERROR_UNSUPPORTED;
    if (normalized[0] == '\0')
        return GRBL_OK;
    if (normalized[0] == '$')
        return process_system_command(normalized);
    if (cnc_runtime.state == STATE_ALARM)
        return GRBL_ERROR_ALARM;
    if (cnc_runtime.state == STATE_CHECK_MODE)
        return check_gcode_line(normalized, update_frequency);
    gcode_motion_block block;
    const char* error = parse_gcode_line(normalized, &block, false);
    if (error != NULL)
        return error;

    pending_motion_block = block;
    pending_motion_error_response = NULL;
    bit_true(motion_block_flags, GCODE_MOTION_PENDING);
    return NULL;
}

/**
 * @brief Service UART receive errors.
 */
static void service_rx_error(void)
{
    (void)UART4_RX_ErrorsGetAndClear();
    GCODE_EnterCriticalAlarm();
    announce_rx_alarm = true;
    pending_response = NULL;
}


/**
 * @brief Service realtime events from the UART.
 * @return true if processing should stop for a reset or alarm.
 */
static bool service_realtime_events(void)
{

    if (bit_istrue(cnc_runtime.execute, EXEC_ALARM)) {
        GCODE_EnterCriticalAlarm();
        uint8_t events = CNC_ExecuteTake(EXEC_ALARM | EXEC_HARD_LIMIT);
        if (cnc_runtime.fault != CNC_FAULT_NONE) {
            /* Say why the step interrupt stopped; the code and detail identify the check. */
            (void)snprintf(fault_message, sizeof(fault_message),
                           "[MSG:Stepper fault %u detail %lu]\r\n",
                           (unsigned int)cnc_runtime.fault,
                           (unsigned long)cnc_runtime.fault_detail);
            pending_response = fault_message;
            cnc_runtime.fault = CNC_FAULT_NONE;
        }
        if (bit_istrue(events, EXEC_HARD_LIMIT)) {
            cnc_runtime.position_referenced = false;
            bit_true(protocol_flags, GCODE_HARD_LIMIT_PENDING);
        }
        return true;
    }

    if (bit_istrue(cnc_runtime.execute, EXEC_RESET)) {
        CNC_State state_at_stop = cnc_runtime.state;

        GCODE_StopMotion();
        (void)CNC_ExecuteTake(EXEC_RESET);
        reset_protocol(true);

        if (GCODE_HardLimitActive()) {
            cnc_runtime.position_referenced = false;
            cnc_runtime.state = STATE_ALARM;
            bit_true(cnc_runtime.alarm_flags, ALARM_RESET_REQUIRED);
            pending_response = GRBL_BANNER_HARD_LIMIT;
        } else if (state_at_stop == STATE_CYCLE ||
            state_at_stop == STATE_JOG ||
            state_at_stop == STATE_HOMING ||
            state_at_stop == STATE_HOLD) {
            cnc_runtime.position_referenced = false;
            cnc_runtime.state = STATE_ALARM;
            pending_response = GRBL_BANNER_ABORT;
        }

        if (!GCODE_SynchronizePlanner())
            GCODE_EnterCriticalAlarm();

        return true;
    }

    if (cnc_runtime.state != STATE_CYCLE && cnc_runtime.state != STATE_JOG &&
        (cnc_runtime.state != STATE_HOLD ||
         bit_istrue(cnc_runtime.suspend, SUSPEND_HOLD_COMPLETE))) {
        (void)CNC_ExecuteTake(EXEC_FEED_HOLD);
    }

    if (!GCODE_HandleCycleStart())
        return true;

    return !GCODE_HandleCycleStop();
}

/**
 * @brief Service pending output to the UART.
 * @return true if there is no more pending output, false otherwise.
 */
static bool service_pending_output(void)
{
    if (pending_response != NULL) {
        if (!UART_SendMessage(pending_response))
            return false;
        pending_response = NULL;
    }
    if (bit_istrue(protocol_flags, GCODE_HARD_LIMIT_PENDING)) {
        pending_response = GRBL_ALARM_HARD_LIMIT;
        bit_false(protocol_flags, GCODE_HARD_LIMIT_PENDING);
        return false;
    }
    if (bit_istrue(protocol_flags, GCODE_SETTINGS_PENDING)) {
        if (!SETTINGS_PrintAll(SETTINGS_GetCurrent()))
            return false;
        bit_false(protocol_flags, GCODE_SETTINGS_PENDING);
    }
    if (announce_rx_alarm) {
        pending_response = GRBL_MSG_RX_ERROR;
        announce_rx_alarm = false;
        return false;
    }

    if (CNC_ExecuteTake(EXEC_STATUS_REPORT) != 0U) {
        pending_response = format_status_report();
        return false;
    }
    return true;
}

/**
 * @brief Receive a single byte from the UART and process it as part of a G-code line.
 */
static void receive_line_byte(void)
{
    if (gc.count == GCODE_QUEUE_SIZE)
        return;

    int16_t input = UART4_ReadByte();
    if (input < 0)
        return;
    if (UART4_RX_ErrorsGet() != 0U)
        return;

    uint8_t byte = (uint8_t)input;
    if (byte == 0x85U || (byte >= 0x90U && byte <= 0x9dU))
        return;

    if (skip_lf) {
        skip_lf = false;
        if (byte == '\n')
            return;
    }

    gcode_command* command = &gc.commands[gc.tail];
    if (byte == '\r' || byte == '\n') {
        gc.tail = (gc.tail + 1U) % GCODE_QUEUE_SIZE;
        gc.count++;
        skip_lf = (byte == '\r');
        return;
    }
    if (byte < 0x20U && byte != '\t') {
        bit_true(command->flags, GCODE_LINE_OVERFLOW);
        return;
    }
    if (byte > 0x7eU || command->length >= GCODE_LINE_SIZE - 1U) {
        bit_true(command->flags, GCODE_LINE_OVERFLOW);
        return;
    }

    command->line[command->length++] = (char)byte;
}

/**
 * @brief Release the currently queued G-code command without processing it.
 */
static void release_queued_command(void)
{
    gcode_command* command = &gc.commands[gc.head];

    command->length = 0;
    command->flags = 0;
    gc.head = (gc.head + 1U) % GCODE_QUEUE_SIZE;
    gc.count--;
}

/**
 * @brief Process the next queued G-code command.
 */
static void process_queued_command(double update_frequency)
{
    // Check if there is a pending motion block that needs to be accepted before processing new commands.
    if (gc.count == 0U)
        return;

    // If there is a pending motion block, we cannot process new commands until it is accepted.
    if (bit_istrue(motion_block_flags, GCODE_MOTION_PENDING)) {

        if (bit_istrue(motion_block_flags, GCODE_MOTION_REJECTED)) {
            pending_response = pending_motion_error_response;
            pending_motion_error_response = NULL;
            release_queued_command();
            bit_false(motion_block_flags, GCODE_MOTION_PENDING);
            bit_false(motion_block_flags, GCODE_MOTION_REJECTED);
            return;
        }

        // Wait for the motion block to be accepted before continuing.
        if (bit_isfalse(motion_block_flags, GCODE_MOTION_ACCEPTED))
            return;

        pending_response = commit_gcode_block(&pending_motion_block);
        release_queued_command();

        // Clear the pending motion block after it has been accepted.
        bit_false(motion_block_flags, GCODE_MOTION_PENDING);
        bit_false(motion_block_flags, GCODE_MOTION_ACCEPTED);
        pending_motion_error_response = NULL;

        return;
    }
    
    // Process the next queued command if there is no pending motion block.
    gcode_command* command = &gc.commands[gc.head];
    const char* response = process_line(command, update_frequency);

    // don't send OK response if there is a pending motion block.
    if (bit_istrue(motion_block_flags, GCODE_MOTION_PENDING))
        return;
    
    // Send the response OK/error and release the command if there is no pending motion block.
    pending_response = response;
    release_queued_command();
}


void GCODE_Tasks(double update_frequency)
{
    UART_Tasks();

    if (UART4_RX_ErrorsGet() != 0U)
        service_rx_error();

    if (service_realtime_events())
        return;


    if (service_pending_output()) {
        if (bit_istrue(protocol_flags, GCODE_RESTORE_RESET_PENDING)) {
            reset_protocol(true);
            if (!GCODE_SynchronizePlanner())
                GCODE_EnterCriticalAlarm();
            return;
        }
        process_queued_command(update_frequency);
    }

    receive_line_byte();
}
