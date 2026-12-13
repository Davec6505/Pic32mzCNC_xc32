#include "gcode_parser.h"
#include "settings.h"
#include "peripheral/uart4.h"
#include "peripheral/uart_utils.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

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
static const char status_idle[] = "<Idle>\r\n";
static const char status_alarm[] = "<Alarm>\r\n";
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

static char line[LINE_SIZE];
static size_t line_length;
static bool line_overflow;
static bool skip_lf;
static bool rx_alarm;
static bool announce_rx_alarm;
static const char* pending_response;
static bool pending_settings;

static void discard_received(void)
{
    int available = UART4_ReadAvailable();
    while (available-- > 0) {
        if (UART4_ReadByte() < 0) break;
    }
}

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
        pending_response = rx_alarm ? status_alarm : status_idle;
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
