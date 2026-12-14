// Leaf: ?IsFinished@CBankFileAsyncData@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CBANK_ASYNC_FINISH_PASS33
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsync.h"
#include "engine/CCriticalSectionLock.h"
bool CBankFileAsyncData::IsFinished() const {
    CCriticalSectionLock lock(BankFile.CriticalSection, false);
    if (Finished) {
        AllowRestart=false;
        return true;
    }
    return false;
}
