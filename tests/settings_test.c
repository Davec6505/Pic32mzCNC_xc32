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
    // Blank flash loads defaults; invalid setting values are rejected in RAM.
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
    // Saved settings and a G28 position survive reinitialization.
    assert(SETTINGS_SaveToFlash(settings));
    assert(SETTINGS_Initialize() == SETTINGS_LOADED);
    assert(SETTINGS_GetCurrent()->steps_per_mm[0] == 123.0f);
    assert(SETTINGS_GetValue(SETTINGS_GetCurrent(), 12) == 0.015f);
    assert(SETTINGS_SetG28Position(position));
    assert(SETTINGS_Initialize() == SETTINGS_LOADED);
    assert(SETTINGS_GetCurrent()->g28_position[3] == 4.0f);
    // A corrupted settings record falls back to defaults.
    NVM_MockCorrupt();
    assert(SETTINGS_Initialize() == SETTINGS_DEFAULTS);
    assert(memcmp(SETTINGS_GetCurrent(), &original, sizeof(original)) == 0);

    // Erase and write failures do not commit persistent setting changes in RAM.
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
    // Missing completion, corrupted readback, reported errors, and busy NVM fail.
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

    // Settings and build output include four-axis values and report queue failures.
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

    // Restoring settings preserves saved parameters and unsaved RAM-only offsets.
    NVM_MockReset();
    assert(SETTINGS_Initialize() == SETTINGS_DEFAULTS);
    settings = SETTINGS_GetCurrent();
    assert(SETTINGS_SetValue(settings, 100, 123.0f));
    assert(SETTINGS_SetWorkCoordinateSystem(0, 1, 2, 3, 4));
    settings->g28_position[AXIS_A] = 5;
    settings->g30_position[AXIS_A] = 6;
    settings->tool_length_offset = 7;
    memcpy(settings->startup_line[0], "G21", sizeof("G21"));
    assert(SETTINGS_SaveToFlash(settings));
    assert(SETTINGS_SetWorkCoordinateSystem(0, 9, 8, 7, 6));
    assert(SETTINGS_RestoreGroup(SETTINGS_RESTORE_SETTINGS));
    assert(settings->steps_per_mm[AXIS_X] == original.steps_per_mm[AXIS_X]);
    assert(settings->wcs[0][AXIS_X] == 9);
    CNC_Settings persisted;
    assert(SETTINGS_LoadFromFlash(&persisted));
    assert(persisted.wcs[0][AXIS_X] == 1);
    assert(persisted.g28_position[AXIS_A] == 5);
    assert(persisted.g30_position[AXIS_A] == 6);
    assert(persisted.tool_length_offset == 7);
    assert(strcmp(persisted.startup_line[0], "G21") == 0);

    // Restoring parameters leaves settings, tool offset, and startup data alone.
    assert(SETTINGS_RestoreGroup(SETTINGS_RESTORE_PARAMETERS));
    assert(SETTINGS_Initialize() == SETTINGS_LOADED);
    assert(settings->wcs[0][AXIS_X] == 0);
    assert(settings->g28_position[AXIS_A] == 0);
    assert(settings->g30_position[AXIS_A] == 0);
    assert(settings->tool_length_offset == 7);
    assert(strcmp(settings->startup_line[0], "G21") == 0);
    assert(settings->steps_per_mm[AXIS_X] == original.steps_per_mm[AXIS_X]);

    assert(SETTINGS_RestoreGroup(SETTINGS_RESTORE_ALL));
    assert(SETTINGS_Initialize() == SETTINGS_LOADED);
    assert(memcmp(settings, &original, sizeof(original)) == 0);

    // A blank device can restore settings without persisting its RAM-only WCS.
    NVM_MockReset();
    assert(SETTINGS_Initialize() == SETTINGS_DEFAULTS);
    assert(SETTINGS_SetWorkCoordinateSystem(0, 9, 0, 0, 0));
    assert(SETTINGS_RestoreGroup(SETTINGS_RESTORE_SETTINGS));
    assert(settings->wcs[0][AXIS_X] == 9);
    assert(SETTINGS_LoadFromFlash(&persisted));
    assert(persisted.wcs[0][AXIS_X] == 0);

    // Failed or invalid restore operations do not commit a new RAM record.
    assert(SETTINGS_SetValue(settings, 100, 123.0f));
    unsigned int previous_erases = NVM_MockEraseCount();
    assert(!SETTINGS_RestoreGroup((SETTINGS_RESTORE_GROUP)99));
    assert(NVM_MockEraseCount() == previous_erases);
    NVM_MockFailErase(true);
    assert(!SETTINGS_RestoreGroup(SETTINGS_RESTORE_ALL));
    assert(settings->steps_per_mm[AXIS_X] == 123.0f);

    puts("Settings tests passed");
    return 0;
}
