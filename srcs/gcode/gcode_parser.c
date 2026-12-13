#include "gcode_parser.h"
#include "motion/planner.h"
#include <math.h>

#define LINE_SIZE 80U

static const char banner[] =
    "Grbl 1.1h ['$' for help]\r\n"
    "[MSG:Motion unavailable]\r\n";
static const char banner_defaults[] =
    "Grbl 1.1h ['$' for help]\r\n"
    "[MSG:Motion unavailable]\r\n"
    "[MSG:Settings defaults loaded; flash empty or invalid]\r\n";
static const char banner_error[] =
    "Grbl 1.1h ['$' for help]\r\n"
    "[MSG:Motion unavailable]\r\n"
    "[MSG:Settings storage error]\r\n";
static const char info[] =
    "[VER:Pic32mzCNC:motion-disabled]\r\n"
    "[OPT:,0,1023]\r\nok\r\n";
static const char help[] = "[HLP:$$ $n=value $I]\r\nok\r\n";
static const char ok[] = "ok\r\n";
static const char unsupported[] = "error:20\r\n";
static const char line_too_long[] = "error:11\r\n";
static const char alarm_locked[] = "error:9\r\n";
static const char rx_error[] = "[MSG:RX error; reset required]\r\n";
static const char settings_error[] = "[MSG:Settings save failed]\r\nerror:20\r\n";
static const char invalid_setting[] = "error:3\r\n";
static const char parser_state_error[] = "[MSG:Parser state report failed]\r\nerror:20\r\n";
static const char status_report_error[] = "[MSG:Status report failed]\r\n";

static char line[LINE_SIZE];
static char parser_state_response[256];
static char status_response[512];
static size_t line_length;
static bool line_overflow;
static bool skip_lf;
static bool rx_alarm;
static bool announce_rx_alarm;
static const char* pending_response;
static bool pending_settings;

static GCODE_ParserState parser_state = {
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
 * @brief Format the current G-code parser state into a response string
 * 
 * @return Pointer to the formatted response string, or an error message if formatting fails
 */
static const char* format_gcode_parser_state(void)
{
    char motion[12];
    int length;
    if (parser_state.motion % 10U == 0U) {
        length = snprintf(motion, sizeof(motion), "%u",
                          (unsigned int)(parser_state.motion / 10U));
    } else {
        length = snprintf(motion, sizeof(motion), "%u.%u",
                          (unsigned int)(parser_state.motion / 10U),
                          (unsigned int)(parser_state.motion % 10U));
    }
    if (length < 0 || (size_t)length >= sizeof(motion)) return parser_state_error;

    length = snprintf(parser_state_response, sizeof(parser_state_response),
        "[GC:G%s G%u G%u G%u G%u G%u M%u%s%s T%u F%.3f S%.3f]\r\nok\r\n",
        motion, (unsigned int)parser_state.wcs + 54U,
        (unsigned int)parser_state.plane,
        (unsigned int)parser_state.units,
        (unsigned int)parser_state.distance, 
        (unsigned int)parser_state.feed_mode,
        (unsigned int)parser_state.spindle,
        parser_state.coolant_mist ? " M7" : "",
        parser_state.coolant_flood ? " M8" : (parser_state.coolant_mist ? "" : " M9"),
        (unsigned int)parser_state.tool, (double)parser_state.feed_rate,
        (double)parser_state.spindle_speed);
    if (length < 0 || (size_t)length >= sizeof(parser_state_response))
        return parser_state_error;
    return parser_state_response;
}

/**
 * @brief Get the current machine position in millimeters for each axis
 * 
 * @param position Array to store the position of each axis
 * @return true if the position was successfully retrieved, false otherwise
 */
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

/**
 * @brief Get the current work offset for each axis
 * 
 * @param offset Array to store the work offset of each axis
 * @return true if the work offset was successfully retrieved, false otherwise
 */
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

/**
 * @brief Convert the machine position and work offset to the reporting units (inches if enabled)
 *
 * @param position Array containing the machine position for each axis
 * @param offset Array containing the work offset for each axis
 */
static void convert_report_units(float position[AXIS_COUNT],
                                 float offset[AXIS_COUNT])
{
    if (!SETTINGS_GetCurrent()->report_inches)
        return;

    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
        if (axis == AXIS_A && A_AXIS_ROTARY)
            continue;

        position[axis] /= 25.4f;
        offset[axis] /= 25.4f;
    }
}

static const char* format_status_report(void)
{
    const CNC_Settings* settings = SETTINGS_GetCurrent();
    float position[AXIS_COUNT];
    float offset[AXIS_COUNT];
    char buffer_state[32] = "";
    bool machine_position = (settings->status_report_mask & 1U) != 0U;
    int precision = settings->report_inches ? 4 : 3;
    int length;

    if (!get_machine_position(position) || !get_work_offset(offset))
        return status_report_error;

    convert_report_units(position, offset);
    if (!machine_position) {
        for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
            position[axis] -= offset[axis];
            if (!isfinite(position[axis]))
                return status_report_error;
        }
    }

    if ((settings->status_report_mask & 2U) != 0U) {
        unsigned int used = planner_buffer_count();
        if (used > PLANNER_BUFFER_SIZE)
            return status_report_error;
        length = snprintf(buffer_state, sizeof(buffer_state), "|Bf:%u,%u",
                          PLANNER_BUFFER_SIZE - used,
                          (unsigned int)UART4_ReadFree());
        if (length < 0 || (size_t)length >= sizeof(buffer_state))
            return status_report_error;
    }

    length = snprintf(status_response, sizeof(status_response),
        "<%s|%s:%.*f,%.*f,%.*f,%.*f|WCO:%.*f,%.*f,%.*f,%.*f%s>\r\n",
        rx_alarm ? "Alarm" : "Idle", machine_position ? "MPos" : "WPos",
        precision, (double)position[0], precision, (double)position[1],
        precision, (double)position[2], precision, (double)position[3],
        precision, (double)offset[0], precision, (double)offset[1],
        precision, (double)offset[2], precision, (double)offset[3],
        buffer_state);
    if (length < 0 || (size_t)length >= sizeof(status_response))
        return status_report_error;
    return status_response;
}

/**
 * @brief Discard any received bytes from the UART buffer
 */
static void discard_received(void)
{
    int available = UART4_ReadAvailable();
    while (available-- > 0) {
        if (UART4_ReadByte() < 0) break;
    }
}

/**
 * @brief Reset the G-code protocol state and clear any pending responses
 */
static void reset_protocol(void)
{
    line_length = 0;
    line_overflow = false;
    skip_lf = false;
    rx_alarm = false;
    announce_rx_alarm = false;
    pending_settings = false;
    (void)UART4_RX_ErrorsGetAndClear();
    discard_received();
    pending_response = banner;
    SETTINGS_SetG92Offset(0.0f, 0.0f, 0.0f, 0.0f);
}

void GCODE_Initialize(void)
{
    UART_Initialize();
    reset_protocol();
    SETTINGS_INIT_STATUS status = SETTINGS_Initialize();
    if (status == SETTINGS_DEFAULTS) pending_response = banner_defaults;
    if (status == SETTINGS_STORAGE_ERROR) pending_response = banner_error;
}

bool GCODE_HasAlarm(void)
{
    return rx_alarm || UART4_RX_ErrorsGet() != 0U;
}

static const char* process_line(void)
{
    char normalized[LINE_SIZE];
    size_t written = 0;
    bool comment = false;

    if (line_overflow) return line_too_long;
    for (size_t i = 0; i < line_length; i++) {
        char c = line[i];
        if (comment) {
            if (c == '(') return unsupported;
            if (c == ')') comment = false;
            continue;
        }
        if (c == ';') break;
        if (c == '(') {
            comment = true;
            continue;
        }
        if (c == ')') return unsupported;
        if (c == ' ' || c == '\t') continue;
        if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
        normalized[written++] = c;
    }
    if (comment) return unsupported;
    normalized[written] = '\0';

    if (written == 0) return ok;
    if (strcmp(normalized, "$I") == 0) return info;
    if (strcmp(normalized, "$G") == 0)
        return format_gcode_parser_state();
    if (strcmp(normalized, "$") == 0) return help;
    if (rx_alarm) return alarm_locked;
    if (strcmp(normalized, "$$") == 0) {
        pending_settings = true;
        return NULL;
    }
    if (normalized[0] == '$' && normalized[1] >= '0' && normalized[1] <= '9') {
        char* end;
        errno = 0;
        unsigned long parameter = strtoul(normalized + 1, &end, 10);
        if (errno == ERANGE || parameter > UINT32_MAX || *end != '=') return invalid_setting;
        char* value_start = end + 1;
        errno = 0;
        float value = strtof(value_start, &end);
        if (errno == ERANGE || end == value_start || *end != '\0') return invalid_setting;
        CNC_Settings candidate;
        memcpy(&candidate, SETTINGS_GetCurrent(), sizeof(candidate));
        if (!SETTINGS_SetValue(&candidate, (uint32_t)parameter, value)) return invalid_setting;
        if (!SETTINGS_SaveToFlash(&candidate)) return settings_error;
        candidate.checksum = SETTINGS_CalculateCRC32(&candidate);
        memcpy(SETTINGS_GetCurrent(), &candidate, sizeof(candidate));
        return ok;
    }
    return unsupported;
}

void GCODE_Tasks(void)
{
    UART_Tasks();

    if (UART4_RX_ErrorsGet() != 0U) {
        (void)UART4_RX_ErrorsGetAndClear();
        rx_alarm = true;
        announce_rx_alarm = true;
        line_length = 0;
        line_overflow = false;
        skip_lf = false;
        pending_response = NULL;
        pending_settings = false;
        discard_received();
    }

    if (pending_response != NULL) {
        if (!UART_SendMessage(pending_response)) return;
        pending_response = NULL;
    }
    if (pending_settings) {
        if (!SETTINGS_PrintAll(SETTINGS_GetCurrent())) return;
        pending_settings = false;
    }
    if (announce_rx_alarm) {
        pending_response = rx_error;
        announce_rx_alarm = false;
        return;
    }

    int16_t input = UART4_ReadByte();
    if (input < 0) return;
    if (UART4_RX_ErrorsGet() != 0U) return;
    uint8_t c = (uint8_t)input;

    if (c == 0x18U) {
        reset_protocol();
        return;
    }
    if (c == '?') {
        pending_response = format_status_report();
        return;
    }
    if (c == '!' || c == '~' || c == 0x85U ||
        (c >= 0x90U && c <= 0x9dU)) return;

    if (skip_lf) {
        skip_lf = false;
        if (c == '\n') return;
    }
    if (c == '\r' || c == '\n') {
        pending_response = process_line();
        line_length = 0;
        line_overflow = false;
        skip_lf = (c == '\r');
        return;
    }
    if (c < 0x20U && c != '\t') {
        line_overflow = true;
        return;
    }
    if (c > 0x7eU || line_length >= LINE_SIZE - 1U) {
        line_overflow = true;
        return;
    }
    line[line_length++] = (char)c;
}
