#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdint.h>
#include <stdbool.h>
#include "globals.h"

/* $10 report-format options. Machine state is not part of this mask. */
#define STATUS_REPORT_MPOS   bit(0)
#define STATUS_REPORT_BUFFER bit(1)


// CNC Controller Settings Structure
typedef struct {
    // Signature for validation
    uint32_t signature;  // 0x47524231 = "GRB1"
    uint16_t version;    // Settings version number
    uint16_t padding;    // Alignment padding
    
    // Step configuration ($0-$5)
    uint32_t step_pulse_time;      // $0 - microseconds (2-255)
    uint32_t step_idle_delay;      // $1 - milliseconds (0-255)
    uint8_t step_pulse_invert;     // $2 - step port invert mask (0-255)
    uint8_t step_direction_invert; // $3 - direction port invert mask (0-255)
    uint8_t step_enable_invert;    // $4 - invert step enable pin (bool as uint8)
    uint8_t limit_pins_invert;     // $5 - invert limit pins (bool as uint8)
    uint8_t probe_invert;          // $6  - probe pin invert (0=active low, 1=active high)

    // Status report and soft limits configuration
    uint8_t status_report_mask;    // $10 - report MPos (bit 0), buffer state (bit 1)
    uint8_t report_inches;         // $13 - 0=mm output, 1=inches output (GRBL v1.1)

    // Soft limits enable flag (0=disabled, 1=enabled)
    uint8_t soft_limits_enable;    // $20 - soft limit enable
    // NOTE: the 3 bytes above fill what was implicit compiler padding after probe_invert,
    // so no existing field offsets are shifted.

    // Arc configuration
    float mm_per_arc_segment;      // Legacy segment length in mm (currently unused)
    float arc_tolerance;           // $12 - Maximum arc chord deviation in mm
    
    // Motion configuration ($100-$132) - Array-based for scalability
    float steps_per_mm[4];         // $100-$103 - Steps per mm [X, Y, Z, A]
    float max_rate[4];             // $110-$113 - Max rate (mm/min) [X, Y, Z, A]
    float acceleration[4];         // $120-$123 - Acceleration (mm/sec^2) [X, Y, Z, A]
    float max_travel[4];           // $130-$133 - Max travel (mm) [X, Y, Z, A]

    // Jerk control — limits how fast acceleration can change ($140-$143)
    // Units: mm/s/step (effective jerk aggressiveness; higher = shorter S-curve ramp)
    // Formula: jerk_ramp_steps = acceleration * steps_per_mm / jerk
    // Low value  → long S-curve ramp  → very smooth, slightly slower acceleration
    // High value → short S-curve ramp → snappier, closer to pure trapezoidal
    float jerk[4];                 // $140-$143 - Jerk [X, Y, Z, A]

    // Spindle configuration
    float spindle_max_rpm;         // $30 - Max spindle speed (RPM)
    float spindle_min_rpm;         // $31 - Min spindle speed (RPM)
    
    // Homing configuration ($20-$27)
    uint8_t hard_limits_enable;    // $21 - Hard limit enable (bool as uint8)
    uint8_t homing_enable;         // $22 - Homing enable (DUAL MODE: UGS boolean 0/1, internal bitmask 0-15)
                                    //       UGS writes $22=1 → firmware uses 0x07 (XYZ enabled)
                                    //       UGS reads $$ → firmware reports 1 if any axis enabled
                                    //       Manual $22=7 works for per-axis control (advanced users)
    uint8_t homing_dir_mask;       // $23 - Homing dir invert mask
    uint8_t laser_mode;            // $32 - 0=CNC mode, 1=laser mode (replaces padding2, same offset)
    float homing_feed_rate;        // $24 - Homing locate feed rate (mm/min)
    float homing_seek_rate;        // $25 - Homing search seek rate (mm/min)
    uint32_t homing_debounce;      // $26 - Homing switch debounce (ms)
    float homing_pull_off;         // $27 - Homing switch pull-off distance (mm)
    
    // Junction deviation for smooth cornering
    float junction_deviation;      // $11 - Junction deviation (mm)
    
    // Work coordinate systems (G54-G59, G92 offset, Tool length offset)
    // GRBL v1.1 standard: 6 work coordinate systems + G92 offset + TLO
    // Array-based for scalability: [WCS_INDEX][AXIS]
    float wcs[WCS_COUNT][AXIS_COUNT];              // G54-G59 work coordinate systems [X, Y, Z, A]
    float tool_length_offset;      // Tool length offset (TLO)

    // G28 / G30 stored machine positions (GRBL v1.1 — persist to NVM)
    // G28.1 / G30.1 saves current machine position; G28 / G30 rapids to it.
    float g28_position[4];         // G28 stored machine position [X, Y, Z, A]
    float g30_position[4];         // G30 stored machine position [X, Y, Z, A]
    
    // TMC5160 runtime tuning ($200-$253) — one slot per axis (0=X,1=Y,2=Z,3=A)
    // Always compiled in so the UI/serial interface can configure TMC5160 params
    // regardless of the compile-time AXIS_x_DRIVER selection.
    // Not currently connected to a hardware driver.
    uint8_t  tmc_mode[4];        // $200-$203: 1=StealthChop 2=SpreadCycle 3=Mixed 4=CoolStep
    uint8_t  tmc_irun[4];        // $210-$213: run current 0-31
    uint8_t  tmc_ihold[4];       // $220-$223: hold current 0-31
    uint8_t  tmc_mres[4];        // $230-$233: microstep resolution (TMC5160_MRES_xxx)
    uint32_t tmc_tpwm_thrs[4];   // $240-$243: Mixed mode StealthChop→SpreadCycle velocity threshold
    uint32_t tmc_tcoolthrs[4];   // $250-$253: CoolStep lower velocity threshold

    // Per-axis driver type — runtime selection exposed via serial ($260-$263)
    // 1 = DRIVER_TMC5160 (SPI + StepDir)   2 = DRIVER_DRV8825 (StepDir only)
    // Runtime driver selection is not currently enabled.
    uint8_t  axis_driver_type[4]; // $260-$263: axis driver type per axis [X, Y, Z, A]

    // Reserved for future startup-line support.
    char startup_line[2][80];

    // CRC32 checksum (for validation)
    uint32_t checksum;
} CNC_Settings;



// Default settings
#define SETTINGS_SIGNATURE 0x47524231  // "GRB1"
// Version tracks the BINARY layout of CNC_Settings.
// v8: TMC5160 fields ($200-$253) and axis_driver_type ($260-$263) are now always
//     compiled in (no #ifdef guard) so the UI/serial interface always exposes them.
#define SETTINGS_VERSION   8

typedef enum {
    SETTINGS_LOADED,
    SETTINGS_DEFAULTS,
    SETTINGS_STORAGE_ERROR,
    SETTINGS_TIMER_ERROR
} SETTINGS_INIT_STATUS;

typedef enum {
    SETTINGS_RESTORE_SETTINGS,
    SETTINGS_RESTORE_PARAMETERS,
    SETTINGS_RESTORE_ALL
} SETTINGS_RESTORE_GROUP;

/** Initialize NVM access and load valid settings, or retain defaults on failure.
 * The return value distinguishes loaded settings, defaults, storage errors, and timer errors.
 */
SETTINGS_INIT_STATUS SETTINGS_Initialize(void);

/** Load validated settings from flash; leave settings unchanged on failure. */
bool SETTINGS_LoadFromFlash(CNC_Settings* settings);

/** Erase, write, and verify settings in flash; return false on storage failure. */
bool SETTINGS_SaveToFlash(const CNC_Settings* settings);

/** Persist settings and update the in-memory settings and cached pulse period. */
bool SETTINGS_Commit(const CNC_Settings* settings);

/** Copy the default settings and their checksum into a non-null destination. */
void SETTINGS_RestoreDefaults(CNC_Settings* settings);

/** Persist one restore group and commit RAM only after a successful save.
 * Restoring settings preserves unsaved RAM work offsets. A failed flash write
 * can invalidate the saved record even though the RAM settings are unchanged.
 */
bool SETTINGS_RestoreGroup(SETTINGS_RESTORE_GROUP group);

/** Validate and update one numbered setting in RAM; return false if invalid. */
bool SETTINGS_SetValue(CNC_Settings* settings, uint32_t parameter, float value);

/** Read a numbered setting; return zero for a null settings pointer or unknown number. */
float SETTINGS_GetValue(const CNC_Settings* settings, uint32_t parameter);

/** Queue the GRBL settings listing and final ok; return false if it cannot be queued. */
bool SETTINGS_PrintAll(const CNC_Settings* settings);

/** Queue the GRBL version and build information; return false on output failure. */
bool SETTINGS_PrintBuildInfo(void);

/** Calculate the settings CRC over the fields preceding checksum. */
uint32_t SETTINGS_CalculateCRC32(const CNC_Settings* settings);

/** Return the mutable in-memory settings; changes are not automatically saved. */
CNC_Settings* SETTINGS_GetCurrent(void);

// Work coordinate system functions; values are in RAM only.
/** Read a G54-G59 offset by index 0-5 into four required output pointers. */
bool SETTINGS_GetWorkCoordinateSystem(uint8_t wcs_number, float* x, float* y, float* z, float* a);  // Get WCS (0=G54, 1=G55, etc.)

/** Set an X/Y/Z/A work offset in RAM; return false for an invalid index. */
bool SETTINGS_SetWorkCoordinateSystem(uint8_t wcs_number, float x, float y, float z, float a);     // Set WCS in RAM

/** Read the temporary G92 offset; individual null output pointers are ignored. */
void SETTINGS_GetG92Offset(float* x, float* y, float* z, float* a);                                // Get G92 offset

/** Set the temporary X/Y/Z/A G92 offset in RAM. */
void SETTINGS_SetG92Offset(float x, float y, float z, float a);                                   // Set G92 offset

/** Return the in-memory tool length offset. */
float SETTINGS_GetToolLengthOffset(void);                                                // Get TLO

/** Persist a tool length offset and update RAM only after a successful save. */
bool SETTINGS_SetToolLengthOffset(float offset);                                         // Set TLO

// G28 / G30 stored machine positions
/** Copy the stored G28 X/Y/Z/A position into the required output array. */
void SETTINGS_GetG28Position(float out[4]);               // Get stored G28 machine position

/** Persist a G28 position and update RAM only after a successful save. */
bool SETTINGS_SetG28Position(const float pos[4]);         // Save current pos as G28 (persists to NVM)

/** Copy the stored G30 X/Y/Z/A position into the required output array. */
void SETTINGS_GetG30Position(float out[4]);               // Get stored G30 machine position

/** Persist a G30 position and update RAM only after a successful save. */
bool SETTINGS_SetG30Position(const float pos[4]);         // Save current pos as G30 (persists to NVM)

/** Update the pulse period based on the current step pulse time and timer frequency; return false if the calculated period is out of range. */
bool SETTINGS_UpdatePulsePeriod(uint32_t timer_frequency);


#endif // SETTINGS_H