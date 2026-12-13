#include "settings.h"
#include "uart_utils.h"
#include "settings_nvm_mock.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static char output[2048];
static bool accepts_output = true;

bool UART_Write(const uint8_t* message, size_t length)
{
    if (!accepts_output) return false;
    assert(length < sizeof(output));
    memcpy(output, message, length);
    output[length] = '\0';
    return true;
}

bool UART_SendMessage(const char* message)
{
    return UART_Write((const uint8_t*)message, strlen(message));
}

int main(void)
{
    NVM_MockReset();
    assert(SETTINGS_Initialize() == SETTINGS_DEFAULTS);
    CNC_Settings* settings = SETTINGS_GetCurrent();
    CNC_Settings original = *settings;
    const float position[4] = {1, 2, 3, 4};

    assert(!SETTINGS_LoadFromFlash(settings));
    assert(SETTINGS_SetValue(settings, 100, 123.0f));
    assert(!SETTINGS_SetValue(settings, 100, 0.0f));
    assert(!SETTINGS_SetValue(settings, 0, 256.0f));
    assert(!SETTINGS_SetValue(settings, 210, 32.0f));
    assert(!SETTINGS_SetValue(settings, 100, NAN));
    assert(!SETTINGS_SetValue(settings, 1, INFINITY));
    assert(!SETTINGS_SetValue(settings, 1, 1.5f));
    assert(SETTINGS_SetValue(settings, 12, 0.015f));
    assert(!SETTINGS_SetValue(settings, 12, 0.0f));
    assert(SETTINGS_GetValue(settings, 12) == 0.015f);
    assert(settings->mm_per_arc_segment == original.mm_per_arc_segment);
    assert(SETTINGS_PrintAll(settings));
    assert(strstr(output, "$12=0.015\r\n") != NULL);
    assert(SETTINGS_SaveToFlash(settings));
    assert(SETTINGS_Initialize() == SETTINGS_LOADED);
    assert(SETTINGS_GetCurrent()->steps_per_mm[0] == 123.0f);
    assert(SETTINGS_GetValue(SETTINGS_GetCurrent(), 12) == 0.015f);
    assert(SETTINGS_SetG28Position(position));
    assert(SETTINGS_Initialize() == SETTINGS_LOADED);
    assert(SETTINGS_GetCurrent()->g28_position[3] == 4.0f);
    NVM_MockCorrupt();
    assert(SETTINGS_Initialize() == SETTINGS_DEFAULTS);
    assert(memcmp(SETTINGS_GetCurrent(), &original, sizeof(original)) == 0);

    NVM_MockFailErase(true);
    assert(!SETTINGS_SaveToFlash(settings));
    assert(!SETTINGS_SetToolLengthOffset(2));
    assert(SETTINGS_GetToolLengthOffset() == 0);
    NVM_MockReset();
    assert(SETTINGS_Initialize() == SETTINGS_DEFAULTS);
    NVM_MockFailWrite(true);
    assert(!SETTINGS_SetG30Position(position));
    assert(SETTINGS_GetCurrent()->g30_position[0] == 0.0f);
    NVM_MockReset();
    assert(SETTINGS_Initialize() == SETTINGS_DEFAULTS);
    NVM_MockSuppressCompletion(true);
    assert(!SETTINGS_SaveToFlash(settings));
    NVM_MockReset();
    assert(SETTINGS_Initialize() == SETTINGS_DEFAULTS);
    NVM_MockCorruptAfterWrite(true);
    assert(!SETTINGS_SaveToFlash(settings));
    NVM_MockReset();
    NVM_MockReportError(true);
    assert(SETTINGS_Initialize() == SETTINGS_STORAGE_ERROR);
    assert(!SETTINGS_SaveToFlash(settings));
    NVM_MockReset();
    NVM_MockBusy(true);
    assert(SETTINGS_Initialize() == SETTINGS_STORAGE_ERROR);
    NVM_MockReset();
    assert(SETTINGS_Initialize() == SETTINGS_DEFAULTS);

    assert(!SETTINGS_PrintAll(NULL));
    assert(SETTINGS_PrintAll(settings));
    assert(strstr(output, "$0=10\r\n") != NULL);
    assert(strstr(output, "$103=80.000\r\n") != NULL);
    assert(strstr(output, "$143=500.000\r\n") != NULL);
    assert(strstr(output, "$203=1\r\n") != NULL);
    assert(strstr(output, "$263=2\r\n") != NULL);
    assert(strstr(output, "\r\nok\r\n") != NULL);
    accepts_output = false;
    assert(!SETTINGS_PrintAll(settings));
    assert(!SETTINGS_PrintBuildInfo());
    accepts_output = true;
    assert(SETTINGS_PrintBuildInfo());
    assert(strstr(output, "[VER:1.1h.20261213:Pic32mzCNC]") != NULL);
    assert(strstr(output, "[OPT:,64,1023]") != NULL);
    puts("Settings tests passed");
    return 0;
}
