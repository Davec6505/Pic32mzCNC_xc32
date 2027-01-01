#include "settings_nvm_mock.h"
#include "peripheral/plib_nvm.h"

#include <assert.h>
#include <string.h>

#define SETTINGS_ADDRESS 0x9d1e8000U

static uint8_t flash[NVM_FLASH_PAGESIZE];
static NVM_CALLBACK callback;
static uintptr_t callback_context;
static bool fail_erase, fail_write, suppress_completion, corrupt_after_write, report_error, busy;
static unsigned int erase_count;
static uint32_t ticks;

void NVM_MockReset(void)
{
    memset(flash, 0xff, sizeof(flash));
    callback = NULL;
    fail_erase = fail_write = suppress_completion = false;
    corrupt_after_write = report_error = false;
    busy = false;
    erase_count = 0;
    ticks = 0;
}

void NVM_MockCorrupt(void) { flash[32] ^= 1U; }
void NVM_MockFailErase(bool fail) { fail_erase = fail; }
void NVM_MockFailWrite(bool fail) { fail_write = fail; }
void NVM_MockCorruptAfterWrite(bool corrupt) { corrupt_after_write = corrupt; }
void NVM_MockReportError(bool error) { report_error = error; }
void NVM_MockBusy(bool value) { busy = value; }
void NVM_MockSuppressCompletion(bool suppress) { suppress_completion = suppress; }
unsigned int NVM_MockEraseCount(void) { return erase_count; }

static unsigned int (*core_timer_source)(void);

void NVM_MockSetCoreTimer(unsigned int (*counter)(void))
{
    core_timer_source = counter;
}

uint32_t CORETIMER_CounterGet(void)
{
    if (core_timer_source != NULL)
        return core_timer_source();
    ticks += 100000U;
    return ticks;
}

void NVM_CallbackRegister(NVM_CALLBACK function, uintptr_t context)
{
    callback = function;
    callback_context = context;
}

static void complete(void)
{
    if (!suppress_completion && callback != NULL) callback(callback_context);
}

void NVM_Initialize(void) { }
bool NVM_IsBusy(void) { return busy; }
NVM_ERROR NVM_ErrorGet(void) { return report_error ? 1U : NVM_ERROR_NONE; }

bool NVM_Read(uint32_t* data, uint32_t length, const uint32_t address)
{
    assert(address == SETTINGS_ADDRESS && length <= sizeof(flash));
    memcpy(data, flash, length);
    return true;
}

bool NVM_PageErase(uint32_t address)
{
    assert(address == SETTINGS_ADDRESS);
    erase_count++;
    if (fail_erase) return false;
    memset(flash, 0xff, sizeof(flash));
    complete();
    return true;
}

bool NVM_RowWrite(uint32_t* data, uint32_t address)
{
    assert(address == SETTINGS_ADDRESS);
    if (fail_write) return false;
    memcpy(flash, data, NVM_FLASH_ROWSIZE);
    if (corrupt_after_write) NVM_MockCorrupt();
    complete();
    return true;
}
