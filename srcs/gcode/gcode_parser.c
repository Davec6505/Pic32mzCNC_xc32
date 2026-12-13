#include "gcode_parser.h"
#include "motion/planner.h"
#include <math.h>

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

static const char* format_gcode_parser_state(void)
{
    char motion[12];
    float report_feed = parser_state.feed_rate;
    int length;

    if (SETTINGS_GetCurrent()->report_inches)
        report_feed /= MM_PER_INCH;
    if (parser_state.motion % 10U == 0U) {
        length = snprintf(motion, sizeof(motion), "%u",
                          (unsigned int)(parser_state.motion / 10U));
    } else {
        length = snprintf(motion, sizeof(motion), "%u.%u",
                          (unsigned int)(parser_state.motion / 10U),
                          (unsigned int)(parser_state.motion % 10U));
    }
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

static bool get_machine_position(float position[AXIS_COUNT])
{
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

static bool get_work_offset(float offset[AXIS_COUNT])
{
    float wcs[AXIS_COUNT];
    float g92[AXIS_COUNT];

    if (!SETTINGS_GetWorkCoordinateSystem(parser_state.wcs,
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

    if (!get_machine_position(position) || !get_work_offset(offset))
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

static void discard_received(void)
{
    int available = UART4_ReadAvailable();
    while (available-- > 0) {
        if (UART4_ReadByte() < 0)
            break;
    }
}

static void reset_parser_state(void)
{
    memcpy(&parser_state, &initial_parser_state, sizeof(parser_state));
}

static void reset_command_fifo(void)
{
    memset(&gc, 0, sizeof(gc));
    skip_lf = false;
}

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

        if (!get_machine_position(check_position))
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

static bool normalize_line(const gcode_command* command,
                           char normalized[GCODE_LINE_SIZE])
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

static const char* check_gcode_line(const char* line)
{
    GCODE_ParserState next = parser_state;
    float axis_values[AXIS_COUNT] = {0};
    float next_position[AXIS_COUNT];
    float offset[AXIS_COUNT];
    float feed = 0.0f;
    unsigned int words = 0U;
    unsigned int groups = 0U;
    const CNC_Settings* settings = SETTINGS_GetCurrent();

    memcpy(next_position, check_position, sizeof(next_position));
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
            if (value == 0.0f || value == 1.0f) {
                mask = GCODE_GROUP_MOTION;
                next.motion = value == 0.0f ? 0U : 10U;
            } else if (value == 20.0f || value == 21.0f) {
                mask = GCODE_GROUP_UNITS;
                next.units = value == 20.0f ? 20U : 21U;
            } else if (value == 90.0f || value == 91.0f) {
                mask = GCODE_GROUP_DISTANCE;
                next.distance = value == 90.0f ? 90U : 91U;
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
            axis_values[axis] = value;
        }
    }

    if (bit_istrue(words, GCODE_WORD_FEED)) {
        next.feed_rate = next.units == 20U ? feed * MM_PER_INCH : feed;
        if (!isfinite(next.feed_rate))
            return GRBL_ERROR_BAD_NUMBER;
    }
    if (next.motion == 10U && next.feed_rate <= 0.0f &&
        (bit_istrue(groups, GCODE_GROUP_MOTION) ||
         bit_istrue(words, GCODE_AXIS_WORDS)))
        return GRBL_ERROR_NO_FEED;
    if (!get_work_offset(offset))
        return GRBL_MSG_PARSER_ERROR;

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        if (bit_isfalse(words, bit(axis)))
            continue;
        float value = axis_values[axis];
        if (next.units == 20U && !(axis == AXIS_A && A_AXIS_ROTARY))
            value *= MM_PER_INCH;
        next_position[axis] = next.distance == 90U ?
            value + offset[axis] : check_position[axis] + value;
        double steps = (double)next_position[axis] * settings->steps_per_mm[axis];
        if (!isfinite(next_position[axis]) ||
            !isfinite(settings->steps_per_mm[axis]) ||
            settings->steps_per_mm[axis] <= 0.0f ||
            !isfinite(steps) || steps < INT32_MIN || steps > INT32_MAX)
            return GRBL_ERROR_BAD_NUMBER;
    }

    parser_state = next;
    memcpy(check_position, next_position, sizeof(check_position));
    return GRBL_OK;
}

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
    return GRBL_ERROR_UNSUPPORTED;
}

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
}

static bool service_realtime_events(void)
{
    bit_true(cnc_runtime.execute, UART4_TakeRealtime());
    if (bit_istrue(cnc_runtime.execute, EXEC_RESET)) {
        reset_protocol(true);
        return true;
    }
    /* Motion control is not implemented yet; preserve the existing no-op. */
    bit_false(cnc_runtime.execute,
              EXEC_FEED_HOLD | EXEC_CYCLE_START | EXEC_CYCLE_STOP);
    return false;
}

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

static void process_queued_command(void)
{
    if (gc.count == 0U)
        return;

    gcode_command* command = &gc.commands[gc.head];
    pending_response = process_line(command);
    command->length = 0;
    command->flags = 0;
    gc.head = (gc.head + 1U) % GCODE_QUEUE_SIZE;
    gc.count--;
}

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
