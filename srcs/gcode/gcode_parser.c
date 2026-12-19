#include "gcode_parser.h"
#include "motion/planner.h"
#include <math.h>


// motion flags
#define GCODE_MOTION_PENDING bit(0)
#define GCODE_MOTION_ACCEPTED bit(1)
#define GCODE_MOTION_REJECTED bit(2)

// G-code parser state groups
#define GCODE_GROUP_MOTION   bit(0)
#define GCODE_GROUP_UNITS    bit(1)
#define GCODE_GROUP_DISTANCE bit(2)
#define GCODE_WORD_FEED      bit(AXIS_COUNT)
#define GCODE_AXIS_WORDS     (bit(AXIS_X) | bit(AXIS_Y) | bit(AXIS_Z) | bit(AXIS_A))
#define MM_PER_INCH 25.4f

static const char help[] = "[HLP:$$ $n=value $I $C]\r\nok\r\n";

static const GCODE_ParserState initial_parser_state = {
    .motion = 0,
    .wcs = 0,
    .plane = 17,
    .units = 21,
    .distance = 90,
    .feed_mode = 94,
    .spindle = 5,
    .coolant_mist = false,
    .coolant_flood = false,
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
static bool skip_lf;
static bool announce_rx_alarm;
static const char* pending_response;
static bool pending_settings;
static GCODE_ParserState parser_state;
static float check_position[AXIS_COUNT];


static const char* machine_state_name(void)
{
    switch (cnc_runtime.state) {
        case STATE_CYCLE:      return "Run";
        case STATE_HOLD:       return "Hold:0";
        case STATE_HOMING:     return "Home";
        case STATE_ALARM:      return "Alarm";
        case STATE_CHECK_MODE: return "Check";
        case STATE_JOG:        return "Jog";
        default:               return "Idle";
    }
}


/**
 * @brief Retrieve the current motion block holding the latest moves. call in scan mode only.
 * @param block Pointer to the motion block structure to be filled.
 * @return 0 if successful, -1 if the motion block is not valid.
 */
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

/**
 * @brief Mark the current motion block as accepted.
 */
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

    if (SETTINGS_GetCurrent()->report_inches)
        report_feed /= MM_PER_INCH;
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
        parser_state.coolant_mist ? " M7" : "",
        parser_state.coolant_flood ? " M8" :
            (parser_state.coolant_mist ? "" : " M9"),
        (unsigned int)parser_state.tool,
        (double)report_feed,
        (double)parser_state.spindle_speed);
    if (length < 0 || (size_t)length >= sizeof(parser_state_response))
        return GRBL_MSG_PARSER_ERROR;

    return parser_state_response;
}


/**
 * @brief Get the current machine position in user units.
 * @param position Array to store the machine position.
 * @return true if the position was successfully retrieved, false otherwise.
 */
bool GCODE_GetMachinePosition(float position[AXIS_COUNT])
{
    if(position == NULL)
        return false;

    const CNC_Settings* settings = SETTINGS_GetCurrent();

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        float steps_per_mm = settings->steps_per_mm[axis];
        if (!isfinite(steps_per_mm) || steps_per_mm <= 0.0f)
            return false;

        position[axis] = (float)cnc_runtime.position_steps[axis] / steps_per_mm;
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
    return true;
}

/**
 * @brief Convert the machine position and work offset to the reporting units.
 * @param position Array containing the machine position.
 * @param offset Array containing the work offset.
 */
static void convert_report_units(float position[AXIS_COUNT],
                                 float offset[AXIS_COUNT])
{
    if (!SETTINGS_GetCurrent()->report_inches)
        return;

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        if (axis == AXIS_A && A_AXIS_ROTARY)
            continue;

        position[axis] /= MM_PER_INCH;
        offset[axis] /= MM_PER_INCH;
    }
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

    convert_report_units(position, offset);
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

/**
 * @brief Synchronize the planner with the current machine position.
 * @return true if the planner was successfully synchronized, false otherwise.
 */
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

/**
 * @brief Reset the G-code protocol state to its initial state.
 * @param report_banner Whether to report the GRBL banner after reset.
 */
static void reset_protocol(bool report_banner)
{
    reset_command_fifo();
    announce_rx_alarm = false;
    pending_settings = false;
    pending_response = report_banner ? GRBL_BANNER : NULL;
    cnc_runtime.state = STATE_IDLE;
    cnc_runtime.execute = 0;
    reset_parser_state();
    (void)UART4_RX_ErrorsGetAndClear();
    discard_received();
    SETTINGS_SetG92Offset(0.0f, 0.0f, 0.0f, 0.0f);
    bit_false(motion_block_flags, GCODE_MOTION_PENDING);
    bit_false(motion_block_flags, GCODE_MOTION_ACCEPTED);
    bit_false(motion_block_flags, GCODE_MOTION_REJECTED);
    pending_motion_error_response = NULL;

}

/**
 * @brief Initialize the G-code parser and protocol.
 */
void GCODE_Initialize(void)
{
    UART_Initialize();
    reset_protocol(true);

    (void)SETTINGS_Initialize();
}

/**
 * @brief Check if the G-code parser is in an alarm state.
 * @return true if the parser is in an alarm state, false otherwise.
 */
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
    if (!SETTINGS_SaveToFlash(&candidate)) {
        *response = GRBL_MSG_SETTINGS_ERROR;
        return true;
    }

    candidate.checksum = SETTINGS_CalculateCRC32(&candidate);
    memcpy(SETTINGS_GetCurrent(), &candidate, sizeof(candidate));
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
    if (strcmp(command, "$G") == 0)
        return format_gcode_parser_state();
    if (strcmp(command, "$") == 0)
        return help;

    if (strcmp(command, "$C") == 0) {
        if (cnc_runtime.state == STATE_CHECK_MODE) {
            reset_parser_state();
            cnc_runtime.state = STATE_IDLE;
            return GRBL_MSG_CHECK_DISABLED;
        }
        if (cnc_runtime.state != STATE_IDLE)
            return GRBL_ERROR_IDLE;

        if (!GCODE_GetMachinePosition(check_position))
            return GRBL_MSG_PARSER_ERROR;
        cnc_runtime.state = STATE_CHECK_MODE;
        return GRBL_MSG_CHECK_ENABLED;
    }

    if (cnc_runtime.state == STATE_ALARM)
        return GRBL_ERROR_ALARM;
    if (strcmp(command, "$$") == 0) {
        pending_settings = true;
        return NULL;
    }

    if (command[1] >= '0' && command[1] <= '9') {
        const char* response;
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
static const char* parse_gcode_line(const char* line, gcode_motion_block* destination){
float feed = 0.0f;
unsigned int words = 0U;
unsigned int groups = 0U;
    gcode_motion_block block = {0};
    block.modal = parser_state;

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
            while (decimal < line && *decimal != '.')
                decimal++;
            if (decimal < line) {
                for (decimal++; decimal < line; decimal++) {
                    if (*decimal != '0')
                        return GRBL_ERROR_UNSUPPORTED;
                }
            }
            if (value == G0 || value == G1) {
                mask = GCODE_GROUP_MOTION;
                block.modal.motion = value == G0 ? G0 : G1;
            } else if (value == G20 || value == G21) {
                mask = GCODE_GROUP_UNITS;
                block.modal.units = value == G20 ? G20 : G21;
            } else if (value == G90 || value == G91) {
                mask = GCODE_GROUP_DISTANCE;
                block.modal.distance = value == G90 ? G90 : G91;
            } else {
                return GRBL_ERROR_UNSUPPORTED;
            }
            if (bit_istrue(groups, mask))
                return GRBL_ERROR_MODAL_GROUP;
            bit_true(groups, mask);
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
      
      if (bit_istrue(words, GCODE_WORD_FEED)) {
          block.modal.feed_rate = block.modal.units == G20 ? feed * MM_PER_INCH : feed;
          if (!isfinite(block.modal.feed_rate))
          return GRBL_ERROR_BAD_NUMBER;
        }
        if (block.modal.motion == G1 && block.modal.feed_rate <= 0.0f &&
            (bit_istrue(groups, GCODE_GROUP_MOTION) ||
            bit_istrue(words, GCODE_AXIS_WORDS)))
            return GRBL_ERROR_NO_FEED;
            
    *destination = block;
     return NULL;
}

/**
 * @brief Check the validity of a G-code line, 
 * @param line Pointer to the G-code line string.
 * @return type motion_target_result_t  if the line is valid, otherwise an error code indicating the type of error.
 */
motion_target_result_t GCODE_CalculateMotionTarget(const gcode_motion_block* block,const float start_position[AXIS_COUNT],float target_position[AXIS_COUNT])
{
    float offset[AXIS_COUNT];
    const CNC_Settings* settings = SETTINGS_GetCurrent();

    memcpy(target_position, start_position, sizeof(float) * AXIS_COUNT);

    //What is the work offset for the current WCS? where is it set?
    if (!get_work_offset(block->modal.wcs, offset))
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

static const char* check_gcode_line(const char* line)
{
    gcode_motion_block block;
    float next_position[AXIS_COUNT];

    const char* error = parse_gcode_line(line, &block);
    if (error != NULL)
        return error;

    motion_target_result_t result = GCODE_CalculateMotionTarget(&block, check_position, next_position);

    switch (result) {
        case MOTION_TARGET_OK:
            break;
        case MOTION_TARGET_INVALID:
            return GRBL_ERROR_INVALID_TARGET;
        case MOTION_TARGET_BAD_SETTINGS:
            return GRBL_ERROR_BAD_NUMBER;
        case MOTION_TARGET_OFFSET_ERROR:
        default:
            return GRBL_MSG_PARSER_ERROR;
    }

    motion_plan_t geometry = {0};

    planner_geometry_result_t geometry_result =
        planner_calculate_geometry(check_position, next_position,
                                   SETTINGS_GetCurrent()->steps_per_mm,
                                   &geometry);

    if (geometry_result == PLANNER_GEOMETRY_INVALID_MOVE)
        return GRBL_ERROR_INVALID_TARGET;

    if (geometry_result != PLANNER_GEOMETRY_OK)
        return GRBL_MSG_PARSER_ERROR;

    parser_state = block.modal;
    memcpy(check_position, next_position, sizeof(check_position));

    return GRBL_OK;
}

/**
 * @brief Process a single G-code line.
 * @param command Pointer to the G-code command structure.
 * @return NULL if the line is processed successfully, otherwise an error string.
 */
static const char* process_line(const gcode_command* command)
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
        return check_gcode_line(normalized);
#ifdef GCODE_MOTION_HANDOFF_TEST
    gcode_motion_block block;
    const char* error = parse_gcode_line(normalized, &block);
    if (error != NULL)
        return error;

    pending_motion_block = block;
    pending_motion_error_response = NULL;
    bit_true(motion_block_flags, GCODE_MOTION_PENDING);
    return NULL;
#else
    return GRBL_ERROR_UNSUPPORTED;
#endif
}

/**
 * @brief Service UART receive errors.
 */
static void service_rx_error(void)
{
    (void)UART4_RX_ErrorsGetAndClear();
    cnc_runtime.state = STATE_ALARM;
    cnc_runtime.execute = 0;
    announce_rx_alarm = true;
    reset_command_fifo();
    pending_response = NULL;
    pending_settings = false;
    discard_received();
    bit_false(motion_block_flags, GCODE_MOTION_ACCEPTED);
    bit_false(motion_block_flags, GCODE_MOTION_PENDING);
    bit_false(motion_block_flags, GCODE_MOTION_REJECTED);
    pending_motion_error_response = NULL;
}


/**
 * @brief Service realtime events from the UART.
 * @return true if a reset was requested, false otherwise.
 */
static bool service_realtime_events(void)
{
    bit_true(cnc_runtime.execute, UART4_TakeRealtime());
    if (bit_istrue(cnc_runtime.execute, EXEC_RESET)) {
        reset_protocol(true);

        if (!GCODE_SynchronizePlanner())
            cnc_runtime.state = STATE_ALARM;

        return true;
    }
    /* Motion control is not implemented yet; preserve the existing no-op. */
    bit_false(cnc_runtime.execute,
              EXEC_FEED_HOLD | EXEC_CYCLE_START | EXEC_CYCLE_STOP);
    return false;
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
    if (pending_settings) {
        if (!SETTINGS_PrintAll(SETTINGS_GetCurrent()))
            return false;
        pending_settings = false;
    }
    if (announce_rx_alarm) {
        pending_response = GRBL_MSG_RX_ERROR;
        announce_rx_alarm = false;
        return false;
    }

    if (bit_istrue(cnc_runtime.execute, EXEC_STATUS_REPORT)) {
        bit_false(cnc_runtime.execute, EXEC_STATUS_REPORT);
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
static void process_queued_command(void)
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

        parser_state = pending_motion_block.modal;
        pending_response = GRBL_OK;
        release_queued_command();

        // Clear the pending motion block after it has been accepted.
        bit_false(motion_block_flags, GCODE_MOTION_PENDING);
        bit_false(motion_block_flags, GCODE_MOTION_ACCEPTED);
        pending_motion_error_response = NULL;

        return;
    }
    
    // Process the next queued command if there is no pending motion block.
    gcode_command* command = &gc.commands[gc.head];
    const char* response = process_line(command);

    // don't send OK response if there is a pending motion block.
    if (bit_istrue(motion_block_flags, GCODE_MOTION_PENDING))
        return;
    
    // Send the response OK/error and release the command if there is no pending motion block.
    pending_response = response;
    release_queued_command();
}


/**
 * @brief Main G-code task handler.
 * This function should be called periodically to handle UART communication,
 * process queued G-code commands, and manage realtime events.
 */
void GCODE_Tasks(void)
{
    UART_Tasks();

    if (UART4_RX_ErrorsGet() != 0U)
        service_rx_error();
    if (service_realtime_events())
        return;
    if (service_pending_output())
        process_queued_command();
    receive_line_byte();
}
