#ifndef SETTINGS_NVM_MOCK_H
#define SETTINGS_NVM_MOCK_H

#include <stdbool.h>

/** Erase the simulated flash and reset all failure controls and counters. */
void NVM_MockReset(void);
/** Corrupt a byte of simulated flash. */
void NVM_MockCorrupt(void);
/** Enable or disable simulated erase failure. */
void NVM_MockFailErase(bool fail);
/** Enable or disable simulated row-write failure. */
void NVM_MockFailWrite(bool fail);
/** Enable or disable corruption immediately after a row write. */
void NVM_MockCorruptAfterWrite(bool corrupt);
/** Control the error reported by the simulated NVM peripheral. */
void NVM_MockReportError(bool error);
/** Control whether the simulated NVM peripheral reports itself busy. */
void NVM_MockBusy(bool busy);
/** Control whether the simulated NVM completion callback is suppressed. */
void NVM_MockSuppressCompletion(bool suppress);
/** Return the number of simulated erase attempts since reset. */
unsigned int NVM_MockEraseCount(void);
/** Supply the core timer count instead of the mock's own free-running counter.
 * Pass NULL to restore the default. */
void NVM_MockSetCoreTimer(unsigned int (*counter)(void));

#endif
