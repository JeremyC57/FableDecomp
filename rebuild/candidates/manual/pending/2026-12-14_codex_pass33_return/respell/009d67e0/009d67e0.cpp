// Leaf: ?DiscardAsyncData@CBankFileAsync@@QAEXAAV?$CCountedPointer@VCBankFileAsyncData@@@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CBANKFILEASYNCDATA_FREEBUFFER
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CBANK_ASYNC_FINISH_PASS33
#define FABLE_RETAIL_CBANKFILEASYNCDATA_ABORT
#define FABLE_RETAIL_CBANKFILEASYNC_UPDATEPENDING_BODY
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANK_DISCARD_PASS33
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsync.h"
#include "engine/CCriticalSectionLock.h"

// Retail-volatile: Finished and AllowRestart in CBankFileAsyncData.h use Ego_r c09d and FableWin bd67.
// Inferred: direct expansion of IsFinished, whose separate owner is strong.
// The bank holds the outer lock while the request lock protects both flags.
static inline bool FinishRead(_RTL_CRITICAL_SECTION& section, const volatile bool& finished,
                              volatile bool& allowRestart)
{
    CCriticalSectionLock lock(section, false);
    if (finished) {
        allowRestart = false;
        return true;
    }
    return false;
}

// Ego_r 00B2A790. The list takes its reference before the caller drops its own.
void CBankFileAsync::DiscardAsyncData(CCountedPointer<CBankFileAsyncData>& data)
{
    CCriticalSectionLock lock(CriticalSection, false);
    CBankFileAsyncData* asyncData = data.Get();
    if (asyncData) {
        if (!FinishRead(asyncData->BankFile.CriticalSection,
                        asyncData->Finished, asyncData->AllowRestart) && !data->Abort())
            DisposalList.push_back(data);
        data.ReleaseData();
    }
    ProcessDisposalList();
}
