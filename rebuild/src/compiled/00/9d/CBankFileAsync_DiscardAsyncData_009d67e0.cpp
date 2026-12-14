// CBankFileAsync::DiscardAsyncData(CCountedPointer<CBankFileAsyncData>& data) -- under the bank lock: a finished read just loses its restart flag; an unfinished one that cannot be aborted now is queued for disposal; the caller's pointer is released, then the disposal list is processed
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D67E0, length 180 bytes (+12 int3), ret 4.
// Callees: CCriticalSectionLock ctor/dtor @ 0x00A62920 / 0x00A629A0 (blocking; the inner lock is the data's own bank's),
// CBankFileAsyncData::Abort @ 0x009D6350, list<CCountedPointer<CBankFileAsyncData>>::push_back @ 0x009D7B00 (catalog
// "_Buynode<CCountedPointer<CSpawnedFuncBase>>", propagated), operator delete @ 0x00BFE9BC, ProcessDisposalList @ 0x009D6730.
// Shape: the inner lock lives in an inline CancelIfFinished() that returns from inside the lock's scope, so the lock's
// destructor is emitted on both return paths and the caller's test threads into them (a bool local spills to bl); the pointer reset releases the count and zeroes Info before Data.
// Layout: retail CBankFileAsyncData (landed OnFileReadCompletion 0x009D54A0): m_pBank +0x28, m_finished +0x44,
// m_completionPending +0x46.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009d67e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
