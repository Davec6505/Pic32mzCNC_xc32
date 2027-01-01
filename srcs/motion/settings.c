#include "settings.h"
#include "peripheral/uart_utils.h"
#include "peripheral/plib_nvm.h"
#include "coretimer.h"
#include "tmr4.h"


#define SETTINGS_FLASH_ADDRESS 0x9d1e8000U
#define SETTINGS_NVM_TIMEOUT_TICKS (CORE_TIMER_FREQUENCY * 2U)

#if defined(__XC32)
#define SETTINGS_COHERENT __attribute__((coherent, aligned(16)))
#else
#define SETTINGS_COHERENT __attribute__((aligned(16)))
#endif

static uint32_t write_data[NVM_FLASH_ROWSIZE / sizeof(uint32_t)] SETTINGS_COHERENT;
static volatile bool nvm_done;
static bool nvm_ready;
typedef char settings_must_fit_in_one_row[sizeof(CNC_Settings) <= NVM_FLASH_ROWSIZE ? 1 : -1];

// G92 coordinate offset (temporary, not persisted to flash)
static float g92_offset[AXIS_COUNT];

static void settings_nvm_callback(uintptr_t context)
{
    (void)context;
    nvm_done = true;
}

static bool wait_for_nvm(bool wait_for_interrupt)
{
    uint32_t start = CORETIMER_CounterGet();
    while ((wait_for_interrupt && !nvm_done) || NVM_IsBusy()) {
        if ((uint32_t)(CORETIMER_CounterGet() - start) >= SETTINGS_NVM_TIMEOUT_TICKS) {
            nvm_ready = false;
            return false;
        }
    }
    if (NVM_ErrorGet() != NVM_ERROR_NONE) {
        nvm_ready = false;
        return false;
    }
    return true;
}

enum {
    DEFAULT_TMC_MODE = 1,
    DEFAULT_AXIS_DRIVER = 2
};

// Global settings instance (loaded at startup)
static CNC_Settings current_settings;

static void SETTINGS_PublishLimitConfig(void)
{
    uint32_t config = 0U;
    if (current_settings.limit_pins_invert != 0U)
        bit_true(config, LIMIT_CONFIG_INVERT);
    if (current_settings.hard_limits_enable != 0U)
        bit_true(config, LIMIT_CONFIG_HARD);
    __atomic_store_n(&cnc_runtime.limit_config, config, __ATOMIC_RELEASE);
}

static bool SETTINGS_CalculatePulsePeriod(uint32_t pulse_us, uint32_t timer_frequency,
                                          uint16_t* pulse_period)
{
    if (pulse_period == NULL || pulse_us < 2U || pulse_us > 255U || timer_frequency == 0U)
        return false;

    uint64_t period = PULSE_PERIOD_FROM_US(pulse_us, timer_frequency);
    if (period == 0U || period > UINT16_MAX)
        return false;

    *pulse_period = (uint16_t)period;
    return true;
}

// Default settings values
static const CNC_Settings default_settings = {
    .signature = SETTINGS_SIGNATURE,
    .version = SETTINGS_VERSION,
    .padding = 0,
    
    // Step configuration
    .step_pulse_time = 10,         // 10 microseconds
    .step_idle_delay = 25,         // 25 milliseconds
    .step_pulse_invert = 0,
    .step_direction_invert = 0,
    .step_enable_invert = 0,       // false as uint8
    .limit_pins_invert = 0,        // false as uint8

    // New GRBL params filling prior implicit padding
    .probe_invert = 0,             // $6  - active-low probe (default)
    .status_report_mask = 3,       // $10 - report MPos + buffer state (GRBL default)
    .report_inches = 0,            // $13 - mm output (default)
    .soft_limits_enable = 0,       // $20 - soft limits off by default
    .laser_mode = 0,               // $32 - CNC mode (not laser)

    // Steps per mm — 16-microstep, 200 steps/rev:
    //   X/Y: GT2 belt, 20-tooth pulley → 40mm/rev → 3200/40 = 80 steps/mm
    //   Z:   M6 leadscrew, 1mm pitch  → 1mm/rev  → 3200/1  = 3200 steps/mm
    //   A:   GT2 belt (same as X/Y)
    .steps_per_mm = {80.0f, 80.0f, 3200.0f, 80.0f},    // [X, Y, Z, A]
    
    // Max rates (mm/min) - Array-based
    // Z limited to 300mm/min (leadscrew — fast rapids risk missed steps)
    .max_rate = {5000.0f, 5000.0f, 300.0f, 5000.0f},   // [X, Y, Z, A]
    
    // Acceleration (mm/sec^2) - Array-based
    .acceleration = {5000.0f, 5000.0f, 200.0f, 500.0f},  // [X, Y, Z, A]
    
    // Max travel (mm) - Array-based
    .max_travel = {300.0f, 300.0f, 100.0f, 360.0f},     // [X, Y, Z, A] ($130-$133)
    
    // Jerk control ($140-$143)
    // jerk_ramp_steps = acceleration * steps_per_mm / jerk
    // Lower jerk value → more steps in S-curve ramp → smoother acceleration transitions
    // Default: 500 for XY/A, 200 for Z (conservative, noticeably smooth)
    .jerk = {500.0f, 500.0f, 200.0f, 500.0f},          // [X, Y, Z, A]

    // Spindle
    .spindle_max_rpm = 24000.0f,
    .spindle_min_rpm = 0.0f,
    
    // Homing
    .hard_limits_enable = 0,       // false as uint8 (disabled by default for safety)
    .homing_enable = 0x07,         // Bit mask: X=bit0, Y=bit1, Z=bit2, A=bit3 (default: XYZ enabled)
    .homing_dir_mask = 0,
    .homing_feed_rate = 500.0f,
    .homing_seek_rate = 2000.0f,
    .homing_debounce = 25,
    .homing_pull_off = 2.0f,
    
    // Junction deviation for smooth cornering  
    .junction_deviation = 0.01f,   // GRBL default: 0.01mm
    
    // Work coordinate systems (G54-G59) - Array-based, all initialized to zero
    .wcs = {
        {0.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 0.0f}
    },
    
 
    // Tool length offset - initialized to zero
    .tool_length_offset = 0.0f,

    // G28 / G30 stored machine positions - initialized to machine origin
    .g28_position = {0.0f, 0.0f, 0.0f, 0.0f},  // [X, Y, Z, A]
    .g30_position = {0.0f, 0.0f, 0.0f, 0.0f},  // [X, Y, Z, A]
    
    // Arc configuration
    .mm_per_arc_segment = 0.5f,    // Legacy segment length (currently unused)
    .arc_tolerance = 0.002f,       // $12 - GRBL default arc tolerance in mm
    
    // TMC5160 runtime defaults ($200-$253)
    // irun=20 (~63% of Vref), ihold=10, mres=4 (16 microsteps), mode=StealthChop
    // These values are not currently connected to a hardware driver.
    .tmc_mode       = {DEFAULT_TMC_MODE, DEFAULT_TMC_MODE,
                       DEFAULT_TMC_MODE, DEFAULT_TMC_MODE},
    .tmc_irun       = {20, 20, 20, 20},
    .tmc_ihold      = {10, 10, 10, 10},
    .tmc_mres       = { 4,  4,  4,  4},  // 4 = TMC5160_MRES_16 (16 microsteps)
    .tmc_tpwm_thrs  = {500, 500, 500, 500},
    .tmc_tcoolthrs  = {0, 0, 0, 0},

    // Per-axis driver type ($260-$263): seeded from compile-time board defaults.
    // After first boot these are overridden by $260-$263 over serial and persisted.
    .axis_driver_type = {DEFAULT_AXIS_DRIVER, DEFAULT_AXIS_DRIVER,
                         DEFAULT_AXIS_DRIVER, DEFAULT_AXIS_DRIVER},

    .checksum = 0  // Will be calculated
};

uint32_t SETTINGS_CalculateCRC32(const CNC_Settings* settings)
{
    // Simple CRC32 implementation
    uint32_t crc = 0xFFFFFFFF;
    const uint8_t* data = (const uint8_t*)settings;
    size_t length = offsetof(CNC_Settings, checksum);
    
    for (size_t i = 0; i < length; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            crc = (crc >> 1) ^ (0xEDB88320 & -(crc & 1));
        }
    }
    
    return ~crc;
}

SETTINGS_INIT_STATUS SETTINGS_Initialize(void)
{
    SETTINGS_INIT_STATUS status = SETTINGS_STORAGE_ERROR;
    SETTINGS_RestoreDefaults(&current_settings);
    nvm_ready = false;
    NVM_CallbackRegister(settings_nvm_callback, 0);
    if (!NVM_IsBusy()) {
        nvm_done = false;
        NVM_Initialize();
        if (wait_for_nvm(false)) {
            nvm_ready = true;
            bool loaded = SETTINGS_LoadFromFlash(&current_settings);
            if (loaded)
                status = SETTINGS_LOADED;
            else if (nvm_ready)
                status = SETTINGS_DEFAULTS;
        }
    }

    SETTINGS_PublishLimitConfig();
    if (!SETTINGS_UpdatePulsePeriod(TMR4_FrequencyGet()))
        return SETTINGS_TIMER_ERROR;

    return status;
}

bool SETTINGS_LoadFromFlash(CNC_Settings* settings)
{
    CNC_Settings loaded;
    if (settings == NULL || !nvm_ready) return false;
    if (!NVM_Read(write_data, sizeof(CNC_Settings), SETTINGS_FLASH_ADDRESS)) {
        nvm_ready = false;
        return false;
    }
    memcpy(&loaded, write_data, sizeof(loaded));
    if (loaded.signature != SETTINGS_SIGNATURE || loaded.version != SETTINGS_VERSION ||
        loaded.checksum != SETTINGS_CalculateCRC32(&loaded)) return false;
    memcpy(settings, &loaded, sizeof(loaded));
    return true;
}

bool SETTINGS_SaveToFlash(const CNC_Settings* settings)
{
    CNC_Settings saved;
    CNC_Settings verified;
    if (settings == NULL || !nvm_ready || NVM_IsBusy()) return false;
    memcpy(&saved, settings, sizeof(saved));
    saved.signature = SETTINGS_SIGNATURE;
    saved.version = SETTINGS_VERSION;
    saved.checksum = SETTINGS_CalculateCRC32(&saved);
    memset(write_data, 0xff, sizeof(write_data));
    memcpy(write_data, &saved, sizeof(saved));
    nvm_done = false;
    if (!NVM_PageErase(SETTINGS_FLASH_ADDRESS)) {
        nvm_ready = false;
        return false;
    }
    if (!wait_for_nvm(true)) return false;
    nvm_done = false;
    if (!NVM_RowWrite(write_data, SETTINGS_FLASH_ADDRESS)) {
        nvm_ready = false;
        return false;
    }
    if (!wait_for_nvm(true)) return false;
    if (!SETTINGS_LoadFromFlash(&verified) || memcmp(&verified, &saved, sizeof(saved)) != 0) {
        nvm_ready = false;
        return false;
    }
    return true;
}

bool SETTINGS_Commit(const CNC_Settings* settings)
{
    if (settings == NULL || settings->step_pulse_time < 2U ||
        settings->step_pulse_time > 255U)
        return false;

    CNC_Settings candidate;
    uint16_t pulse_period;
    memcpy(&candidate, settings, sizeof(candidate));
    candidate.signature = SETTINGS_SIGNATURE;
    candidate.version = SETTINGS_VERSION;
    if (!SETTINGS_CalculatePulsePeriod(candidate.step_pulse_time, TMR4_FrequencyGet(),
                                       &pulse_period)) {
        bit_true(cnc_runtime.settings_flags, SETTINGS_TIMER_FAULT);
        return false;
    }
    bit_false(cnc_runtime.settings_flags, SETTINGS_TIMER_FAULT);

    if (!SETTINGS_SaveToFlash(&candidate))
        return false;

    candidate.checksum = SETTINGS_CalculateCRC32(&candidate);
    memcpy(&current_settings, &candidate, sizeof(candidate));
    SETTINGS_PublishLimitConfig();
    cnc_runtime.pulse_period = pulse_period;
    if (candidate.step_pulse_time != default_settings.step_pulse_time)
        bit_false(cnc_runtime.settings_flags, SETTINGS_PULSE_DEFAULTED);
    return true;
}

void SETTINGS_RestoreDefaults(CNC_Settings* settings)
{
    if (!settings) return;
    
    memcpy(settings, &default_settings, sizeof(CNC_Settings));
    settings->checksum = SETTINGS_CalculateCRC32(settings);
}

bool SETTINGS_RestoreGroup(SETTINGS_RESTORE_GROUP group)
{
    CNC_Settings candidate;
    float ram_wcs[WCS_COUNT][AXIS_COUNT];
    bool preserve_ram_wcs = false;

    switch (group) {
        case SETTINGS_RESTORE_SETTINGS: {
            CNC_Settings persisted;
            if (!SETTINGS_LoadFromFlash(&persisted)) {
                if (!nvm_ready)
                    return false;
                SETTINGS_RestoreDefaults(&persisted);
            }
            memcpy(ram_wcs, current_settings.wcs, sizeof(ram_wcs));
            preserve_ram_wcs = true;
            SETTINGS_RestoreDefaults(&candidate);
            memcpy(candidate.wcs, persisted.wcs, sizeof(candidate.wcs));
            memcpy(candidate.g28_position, persisted.g28_position, sizeof(candidate.g28_position));
            memcpy(candidate.g30_position, persisted.g30_position, sizeof(candidate.g30_position));
            candidate.tool_length_offset = persisted.tool_length_offset;
            memcpy(candidate.startup_line, persisted.startup_line, sizeof(candidate.startup_line));
            break;
        }
        case SETTINGS_RESTORE_PARAMETERS:
            memcpy(&candidate, &current_settings, sizeof(candidate));
            memset(candidate.wcs, 0, sizeof(candidate.wcs));
            memset(candidate.g28_position, 0, sizeof(candidate.g28_position));
            memset(candidate.g30_position, 0, sizeof(candidate.g30_position));
            break;
        case SETTINGS_RESTORE_ALL:
            SETTINGS_RestoreDefaults(&candidate);
            break;
        default:
            return false;
    }

    if (!SETTINGS_Commit(&candidate))
        return false;
    if (preserve_ram_wcs)
        memcpy(current_settings.wcs, ram_wcs, sizeof(ram_wcs));
    return true;
}

bool SETTINGS_SetValue(CNC_Settings* settings, uint32_t parameter, float value)
{
    if (!settings) return false;
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    if ((bits & 0x7f800000U) == 0x7f800000U || value < 0.0f) return false;

    bool integer = parameter <= 6U || parameter == 10U || parameter == 13U ||
        (parameter >= 20U && parameter <= 23U) || parameter == 26U ||
        parameter == 32U || (parameter >= 200U && parameter <= 263U);
    if (integer) {
        if (value >= 4294967296.0f || (float)(uint32_t)value != value) return false;
        if ((parameter <= 6U || parameter == 10U || parameter == 23U) && value > 255.0f)
            return false;
        if ((parameter == 4U || parameter == 5U || parameter == 6U ||
             parameter == 13U || parameter == 20U || parameter == 21U ||
             parameter == 32U) && value > 1.0f) return false;
        if (parameter == 0U && value < 2.0f) return false;
        if (parameter == 22U && value > 15.0f) return false;
        if (parameter >= 200U && parameter <= 203U && (value < 1.0f || value > 4.0f))
            return false;
        if (((parameter >= 210U && parameter <= 213U) ||
             (parameter >= 220U && parameter <= 223U)) && value > 31.0f) return false;
        if (parameter >= 230U && parameter <= 233U && value > 8.0f) return false;
        if (((parameter >= 240U && parameter <= 243U) ||
             (parameter >= 250U && parameter <= 253U)) && value > 1048575.0f) return false;
        if (parameter >= 260U && parameter <= 263U && (value < 1.0f || value > 2.0f))
            return false;
    }
    if ((parameter == 12U || (parameter >= 100U && parameter <= 143U)) &&
        value <= 0.0f) return false;

    switch (parameter) {
        // Step configuration
        case 0: settings->step_pulse_time = (uint32_t)value; break;
        case 1: settings->step_idle_delay = (uint32_t)value; break;
        case 2: settings->step_pulse_invert = (uint8_t)value; break;
        case 3: settings->step_direction_invert = (uint8_t)value; break;
        case 4: settings->step_enable_invert = (uint8_t)value; break;
        case 5:  settings->limit_pins_invert    = (uint8_t)value; break;
        case 6:  settings->probe_invert          = (uint8_t)value; break;
        // Reporting / arc
        case 10: settings->status_report_mask    = (uint8_t)value; break;
        case 11: settings->junction_deviation    = value;          break;
        case 12: settings->arc_tolerance        = value;          break;
        case 13: settings->report_inches         = (uint8_t)(value != 0.0f); break;
        
        // Steps per mm ($100-$103) - Array-based
        case 100: settings->steps_per_mm[AXIS_X] = value; break;
        case 101: settings->steps_per_mm[AXIS_Y] = value; break;
        case 102: settings->steps_per_mm[AXIS_Z] = value; break;
        case 103: settings->steps_per_mm[AXIS_A] = value; break;
        
        // Max rates ($110-$113) - Array-based
        case 110: settings->max_rate[AXIS_X] = value; break;
        case 111: settings->max_rate[AXIS_Y] = value; break;
        case 112: settings->max_rate[AXIS_Z] = value; break;
        case 113: settings->max_rate[AXIS_A] = value; break;
        
        // Acceleration ($120-$123) - Array-based
        case 120: settings->acceleration[AXIS_X] = value; break;
        case 121: settings->acceleration[AXIS_Y] = value; break;
        case 122: settings->acceleration[AXIS_Z] = value; break;
        case 123: settings->acceleration[AXIS_A] = value; break;
        
        // Max travel ($130-$133) - Array-based
        case 130: settings->max_travel[AXIS_X] = value; break;
        case 131: settings->max_travel[AXIS_Y] = value; break;
        case 132: settings->max_travel[AXIS_Z] = value; break;
        case 133: settings->max_travel[AXIS_A] = value; break;
        
        // Jerk ($140-$143) - S-curve ramp aggressiveness
        case 140: settings->jerk[AXIS_X] = value; break;
        case 141: settings->jerk[AXIS_Y] = value; break;
        case 142: settings->jerk[AXIS_Z] = value; break;
        case 143: settings->jerk[AXIS_A] = value; break;
        
        // Spindle / laser
        case 30: settings->spindle_max_rpm = value;                         break;
        case 31: settings->spindle_min_rpm = value;                         break;
        case 32: settings->laser_mode      = (uint8_t)(value != 0.0f);      break;

        // Limits & homing
        case 20: settings->soft_limits_enable = (uint8_t)value; break;
        case 21: settings->hard_limits_enable = (uint8_t)value; break;
        case 22:
            // ✅ UGS COMPATIBILITY: Translate boolean 0/1 to bitmask
            // When UGS sends $22=1, enable XYZ axes (0b0111 = 7)
            // When UGS sends $22=0, disable all axes (0b0000 = 0)
            // Direct bitmask values (2-255) pass through unchanged for manual control
            if ((uint8_t)value == 1) {
                settings->homing_enable = 0x07;  // XYZ enabled (bit 0=X, 1=Y, 2=Z)
            } else if ((uint8_t)value == 0) {
                settings->homing_enable = 0x00;  // All disabled
            } else {
                settings->homing_enable = (uint8_t)value;  // Direct bitmask (advanced users)
            }
            break;
        case 23: settings->homing_dir_mask = (uint8_t)value; break;
        case 24: settings->homing_feed_rate = value; break;
        case 25: settings->homing_seek_rate = value; break;
        case 26: {
            // IEEE-754 check remains effective with the firmware's -ffast-math.
            uint32_t bits;
            memcpy(&bits, &value, sizeof(bits));
            if ((bits & 0x7f800000U) == 0x7f800000U ||
                value < 0.0f || value >= 4294967296.0f) {
                return false;  // Parser reports error:3; leave the saved value unchanged.
            }
            settings->homing_debounce = (uint32_t)value;
            break;
        }
        case 27: settings->homing_pull_off = value; break;
        
        // TMC5160 axis mode ($200-$203)
        case 200: settings->tmc_mode[0] = (uint8_t)value; break;
        case 201: settings->tmc_mode[1] = (uint8_t)value; break;
        case 202: settings->tmc_mode[2] = (uint8_t)value; break;
        case 203: settings->tmc_mode[3] = (uint8_t)value; break;

        // TMC5160 run current ($210-$213)
        case 210: settings->tmc_irun[0] = (uint8_t)value; break;
        case 211: settings->tmc_irun[1] = (uint8_t)value; break;
        case 212: settings->tmc_irun[2] = (uint8_t)value; break;
        case 213: settings->tmc_irun[3] = (uint8_t)value; break;

        // TMC5160 hold current ($220-$223)
        case 220: settings->tmc_ihold[0] = (uint8_t)value; break;
        case 221: settings->tmc_ihold[1] = (uint8_t)value; break;
        case 222: settings->tmc_ihold[2] = (uint8_t)value; break;
        case 223: settings->tmc_ihold[3] = (uint8_t)value; break;

        // TMC5160 microstep resolution ($230-$233)
        case 230: settings->tmc_mres[0] = (uint8_t)value; break;
        case 231: settings->tmc_mres[1] = (uint8_t)value; break;
        case 232: settings->tmc_mres[2] = (uint8_t)value; break;
        case 233: settings->tmc_mres[3] = (uint8_t)value; break;

        // TMC5160 StealthChop->SpreadCycle threshold ($240-$243)
        case 240: settings->tmc_tpwm_thrs[0] = (uint32_t)value; break;
        case 241: settings->tmc_tpwm_thrs[1] = (uint32_t)value; break;
        case 242: settings->tmc_tpwm_thrs[2] = (uint32_t)value; break;
        case 243: settings->tmc_tpwm_thrs[3] = (uint32_t)value; break;

        // TMC5160 CoolStep lower threshold ($250-$253)
        case 250: settings->tmc_tcoolthrs[0] = (uint32_t)value; break;
        case 251: settings->tmc_tcoolthrs[1] = (uint32_t)value; break;
        case 252: settings->tmc_tcoolthrs[2] = (uint32_t)value; break;
        case 253: settings->tmc_tcoolthrs[3] = (uint32_t)value; break;

        // Per-axis driver type ($260-$263): 1=DRIVER_TMC5160, 2=DRIVER_DRV8825
        case 260: settings->axis_driver_type[0] = (uint8_t)value; break;
        case 261: settings->axis_driver_type[1] = (uint8_t)value; break;
        case 262: settings->axis_driver_type[2] = (uint8_t)value; break;
        case 263: settings->axis_driver_type[3] = (uint8_t)value; break;

        default:
            return false;  // Invalid parameter
    }
    
    return true;
}

float SETTINGS_GetValue(const CNC_Settings* settings, uint32_t parameter)
{
    if (!settings) return 0.0f;
    
    switch (parameter) {
        case 0: return (float)settings->step_pulse_time;
        case 1: return (float)settings->step_idle_delay;
        case 2: return (float)settings->step_pulse_invert;
        case 3: return (float)settings->step_direction_invert;
        case 4: return (float)settings->step_enable_invert;
        case 5:  return (float)settings->limit_pins_invert;
        case 6:  return (float)settings->probe_invert;
        case 10: return (float)settings->status_report_mask;
        case 11: return settings->junction_deviation;
        case 12: return settings->arc_tolerance;
        case 13: return (float)settings->report_inches;
        // Steps per mm ($100-$103) - Array-based
        case 100: return settings->steps_per_mm[AXIS_X];
        case 101: return settings->steps_per_mm[AXIS_Y];
        case 102: return settings->steps_per_mm[AXIS_Z];
        case 103: return settings->steps_per_mm[AXIS_A];
        
        // Max rates ($110-$113) - Array-based
        case 110: return settings->max_rate[AXIS_X];
        case 111: return settings->max_rate[AXIS_Y];
        case 112: return settings->max_rate[AXIS_Z];
        case 113: return settings->max_rate[AXIS_A];
        
        // Acceleration ($120-$123) - Array-based
        case 120: return settings->acceleration[AXIS_X];
        case 121: return settings->acceleration[AXIS_Y];
        case 122: return settings->acceleration[AXIS_Z];
        case 123: return settings->acceleration[AXIS_A];
        
        // Max travel ($130-$133) - Array-based
        case 130: return settings->max_travel[AXIS_X];
        case 131: return settings->max_travel[AXIS_Y];
        case 132: return settings->max_travel[AXIS_Z];
        case 133: return settings->max_travel[AXIS_A];
        
        // Jerk ($140-$143)
        case 140: return settings->jerk[AXIS_X];
        case 141: return settings->jerk[AXIS_Y];
        case 142: return settings->jerk[AXIS_Z];
        case 143: return settings->jerk[AXIS_A];

        case 30: return settings->spindle_max_rpm;
        case 31: return settings->spindle_min_rpm;
        case 32: return (float)settings->laser_mode;
        
        case 20: return (float)settings->soft_limits_enable;
        case 21: return (float)settings->hard_limits_enable;
        case 22: return (float)settings->homing_enable;
        case 23: return (float)settings->homing_dir_mask;
        case 24: return settings->homing_feed_rate;
        case 25: return settings->homing_seek_rate;
        case 26: return (float)settings->homing_debounce;
        case 27: return settings->homing_pull_off;

        case 200: return (float)settings->tmc_mode[0];
        case 201: return (float)settings->tmc_mode[1];
        case 202: return (float)settings->tmc_mode[2];
        case 203: return (float)settings->tmc_mode[3];

        case 210: return (float)settings->tmc_irun[0];
        case 211: return (float)settings->tmc_irun[1];
        case 212: return (float)settings->tmc_irun[2];
        case 213: return (float)settings->tmc_irun[3];

        case 220: return (float)settings->tmc_ihold[0];
        case 221: return (float)settings->tmc_ihold[1];
        case 222: return (float)settings->tmc_ihold[2];
        case 223: return (float)settings->tmc_ihold[3];

        case 230: return (float)settings->tmc_mres[0];
        case 231: return (float)settings->tmc_mres[1];
        case 232: return (float)settings->tmc_mres[2];
        case 233: return (float)settings->tmc_mres[3];

        case 240: return (float)settings->tmc_tpwm_thrs[0];
        case 241: return (float)settings->tmc_tpwm_thrs[1];
        case 242: return (float)settings->tmc_tpwm_thrs[2];
        case 243: return (float)settings->tmc_tpwm_thrs[3];

        case 250: return (float)settings->tmc_tcoolthrs[0];
        case 251: return (float)settings->tmc_tcoolthrs[1];
        case 252: return (float)settings->tmc_tcoolthrs[2];
        case 253: return (float)settings->tmc_tcoolthrs[3];

        case 260: return (float)settings->axis_driver_type[0];
        case 261: return (float)settings->axis_driver_type[1];
        case 262: return (float)settings->axis_driver_type[2];
        case 263: return (float)settings->axis_driver_type[3];

        default:
            return 0.0f;
    }
}

static bool append_setting(char* buffer, size_t capacity, size_t* used,
                           const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int written = vsnprintf(buffer + *used, capacity - *used, format, args);
    va_end(args);
    if (written < 0 || (size_t)written >= capacity - *used) return false;
    *used += (size_t)written;
    return true;
}

bool SETTINGS_PrintAll(const CNC_Settings* settings)
{
    if (settings == NULL) return false;
    static char buffer[3072];
    size_t used = 0;
#define APPEND(...) do { if (!append_setting(buffer, sizeof(buffer), &used, __VA_ARGS__)) return false; } while (0)
    if (bit_istrue(cnc_runtime.settings_flags, SETTINGS_PULSE_DEFAULTED))
        APPEND("%s", GRBL_MSG_PULSE_DEFAULTED);
    if (bit_istrue(cnc_runtime.settings_flags, SETTINGS_TIMER_FAULT))
        APPEND("%s", GRBL_MSG_TIMER_ERROR);
    APPEND("$0=%u\r\n", (unsigned int)settings->step_pulse_time);
    APPEND("$1=%u\r\n", (unsigned int)settings->step_idle_delay);
    APPEND("$2=%u\r\n", (unsigned int)settings->step_pulse_invert);
    APPEND("$3=%u\r\n", (unsigned int)settings->step_direction_invert);
    APPEND("$4=%u\r\n", (unsigned int)settings->step_enable_invert);
    APPEND("$5=%u\r\n", (unsigned int)settings->limit_pins_invert);
    APPEND("$6=%u\r\n", (unsigned int)settings->probe_invert);
    APPEND("$10=%u\r\n", (unsigned int)settings->status_report_mask);
    APPEND("$11=%.3f\r\n", (double)settings->junction_deviation);
    APPEND("$12=%.3f\r\n", (double)settings->arc_tolerance);
    APPEND("$13=%u\r\n", (unsigned int)settings->report_inches);
    APPEND("$20=%u\r\n", (unsigned int)settings->soft_limits_enable);
    APPEND("$21=%u\r\n", (unsigned int)settings->hard_limits_enable);
    APPEND("$22=%u\r\n", settings->homing_enable ? 1U : 0U);
    APPEND("$23=%u\r\n", (unsigned int)settings->homing_dir_mask);
    APPEND("$24=%.3f\r\n", (double)settings->homing_feed_rate);
    APPEND("$25=%.3f\r\n", (double)settings->homing_seek_rate);
    APPEND("$26=%u\r\n", (unsigned int)settings->homing_debounce);
    APPEND("$27=%.3f\r\n", (double)settings->homing_pull_off);
    APPEND("$30=%.3f\r\n", (double)settings->spindle_max_rpm);
    APPEND("$31=%.3f\r\n", (double)settings->spindle_min_rpm);
    APPEND("$32=%u\r\n", (unsigned int)settings->laser_mode);

    const float* float_groups[] = {
        settings->steps_per_mm, settings->max_rate, settings->acceleration,
        settings->max_travel, settings->jerk
    };
    for (unsigned int group = 0; group < 5U; group++) {
        for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
            APPEND("$%u=%.3f\r\n", 100U + group * 10U + axis,
                   (double)float_groups[group][axis]);
        }
    }

    const uint8_t* byte_groups[] = {
        settings->tmc_mode, settings->tmc_irun, settings->tmc_ihold,
        settings->tmc_mres
    };
    for (unsigned int group = 0; group < 4U; group++) {
        for (unsigned int axis = 0; axis < AXIS_COUNT; axis++) {
            APPEND("$%u=%u\r\n", 200U + group * 10U + axis,
                   (unsigned int)byte_groups[group][axis]);
        }
    }
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        APPEND("$%u=%lu\r\n", 240U + axis, (unsigned long)settings->tmc_tpwm_thrs[axis]);
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        APPEND("$%u=%lu\r\n", 250U + axis, (unsigned long)settings->tmc_tcoolthrs[axis]);
    for (unsigned int axis = 0; axis < AXIS_COUNT; axis++)
        APPEND("$%u=%u\r\n", 260U + axis, (unsigned int)settings->axis_driver_type[axis]);
    APPEND("\r\nok\r\n");
#undef APPEND

    if (!UART_Write((const uint8_t*)buffer, used))
        return false;

    bit_false(cnc_runtime.settings_flags, SETTINGS_PULSE_DEFAULTED);
    return true;

}

bool SETTINGS_PrintBuildInfo(void)
{
    return UART_SendMessage(GRBL_BUILD_INFO);
}

CNC_Settings* SETTINGS_GetCurrent(void)
{
    return &current_settings;
}

bool SETTINGS_GetWorkCoordinateSystem(uint8_t wcs_number, float* x, float* y, float* z, float* a) {
    // Validate input parameters
    if (wcs_number > WCS_COUNT - 1 || !x || !y || !z || !a)
         return false;  // G54-G59 only
    
    // Array-based access - dereference the correct WCS pointer in thearrays based on the WCS number
    const float (*wcs)[AXIS_COUNT] = NULL;
    switch (wcs_number) {
        case 0: wcs = &current_settings.wcs[0]; break;  // G54
        case 1: wcs = &current_settings.wcs[1]; break;  // G55
        case 2: wcs = &current_settings.wcs[2]; break;  // G56
        case 3: wcs = &current_settings.wcs[3]; break;  // G57
        case 4: wcs = &current_settings.wcs[4]; break;  // G58
        case 5: wcs = &current_settings.wcs[5]; break;  // G59
    }
    
    if (wcs) {
        *x = (*wcs)[0];  // X
        *y = (*wcs)[1];  // Y
        *z = (*wcs)[2];  // Z
        *a = (*wcs)[3];  // A
        return true;
    }
    return false;
}

bool SETTINGS_SetWorkCoordinateSystem(uint8_t wcs_number, float x, float y, float z, float a) {
    if (wcs_number > WCS_COUNT - 1) return false;  // G54-G59 only
    
    // Array-based access - cleaner and scalable
    float (*wcs)[AXIS_COUNT] = NULL;
    switch (wcs_number) {
        case 0: wcs = &current_settings.wcs[0]; break;  // G54
        case 1: wcs = &current_settings.wcs[1]; break;  // G55
        case 2: wcs = &current_settings.wcs[2]; break;  // G56
        case 3: wcs = &current_settings.wcs[3]; break;  // G57
        case 4: wcs = &current_settings.wcs[4]; break;  // G58
        case 5: wcs = &current_settings.wcs[5]; break;  // G59
    }
    
    if (wcs) {
        (*wcs)[0] = x;  // X
        (*wcs)[1] = y;  // Y
        (*wcs)[2] = z;  // Z
        (*wcs)[3] = a;  // A
        return true;
    }
    return false;
}

void SETTINGS_GetG92Offset( float* x, float* y, float* z, float* a) {
  if (x) *x = g92_offset[0];  // X
  if (y) *y = g92_offset[1];  // Y
  if (z) *z = g92_offset[2];  // Z
  if (a) *a = g92_offset[3];  // A
}

void SETTINGS_SetG92Offset( float x, float y, float z, float a) {

    // Note: G92 is typically not saved to flash (temporary offset)
    // Update G92 offset in RAM only (temporary) not declared in CNC_Settings structure
    g92_offset[0] = x;  // X
    g92_offset[1] = y;  // Y
    g92_offset[2] = z;  // Z
    g92_offset[3] = a;  // A
}

float SETTINGS_GetToolLengthOffset(void) {
    return current_settings.tool_length_offset;
}

bool SETTINGS_SetToolLengthOffset(float offset) {
    CNC_Settings candidate;
    memcpy(&candidate, &current_settings, sizeof(candidate));
    candidate.tool_length_offset = offset;
    candidate.checksum = SETTINGS_CalculateCRC32(&candidate);
    if (!SETTINGS_SaveToFlash(&candidate)) return false;
    memcpy(&current_settings, &candidate, sizeof(candidate));
    return true;
}

void SETTINGS_GetG28Position(float out[4]) {
    for (int i = 0; i < 4; i++) out[i] = current_settings.g28_position[i];
}

bool SETTINGS_SetG28Position(const float pos[4]) {
    if (pos == NULL) return false;
    CNC_Settings candidate;
    memcpy(&candidate, &current_settings, sizeof(candidate));
    for (int i = 0; i < 4; i++) candidate.g28_position[i] = pos[i];
    candidate.checksum = SETTINGS_CalculateCRC32(&candidate);
    if (!SETTINGS_SaveToFlash(&candidate)) return false;
    memcpy(&current_settings, &candidate, sizeof(candidate));
    return true;
}

void SETTINGS_GetG30Position(float out[4]) {
    for (int i = 0; i < 4; i++) out[i] = current_settings.g30_position[i];
}

bool SETTINGS_SetG30Position(const float pos[4]) {
    if (pos == NULL) return false;
    CNC_Settings candidate;
    memcpy(&candidate, &current_settings, sizeof(candidate));
    for (int i = 0; i < 4; i++) candidate.g30_position[i] = pos[i];
    candidate.checksum = SETTINGS_CalculateCRC32(&candidate);
    if (!SETTINGS_SaveToFlash(&candidate)) return false;
    memcpy(&current_settings, &candidate, sizeof(candidate));
    return true;
}

bool SETTINGS_UpdatePulsePeriod(uint32_t timer_frequency)
{
    uint32_t pulse_us = current_settings.step_pulse_time;

    if (pulse_us < 2U || pulse_us > 255U)
        pulse_us = default_settings.step_pulse_time;

    uint16_t pulse_period;
    if (!SETTINGS_CalculatePulsePeriod(pulse_us, timer_frequency, &pulse_period)) {
        bit_true(cnc_runtime.settings_flags, SETTINGS_TIMER_FAULT);
        return false;
    }

    if (pulse_us != current_settings.step_pulse_time) {
        current_settings.step_pulse_time = pulse_us;
        bit_true(cnc_runtime.settings_flags, SETTINGS_PULSE_DEFAULTED);
    }

    cnc_runtime.pulse_period = pulse_period;
    bit_false(cnc_runtime.settings_flags, SETTINGS_TIMER_FAULT);
    return true;
}
