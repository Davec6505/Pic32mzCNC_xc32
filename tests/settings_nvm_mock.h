#ifndef SETTINGS_NVM_MOCK_H
#define SETTINGS_NVM_MOCK_H

#include <stdbool.h>

void NVM_MockReset(void);
void NVM_MockCorrupt(void);
void NVM_MockFailErase(bool fail);
void NVM_MockFailWrite(bool fail);
void NVM_MockCorruptAfterWrite(bool corrupt);
void NVM_MockReportError(bool error);
void NVM_MockBusy(bool busy);
void NVM_MockSuppressCompletion(bool suppress);
unsigned int NVM_MockEraseCount(void);

#endif
