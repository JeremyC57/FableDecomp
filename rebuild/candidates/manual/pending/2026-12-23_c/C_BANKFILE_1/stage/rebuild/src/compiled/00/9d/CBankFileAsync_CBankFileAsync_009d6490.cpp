// CBankFileAsync::~CBankFileAsync() -- under the lock of the bank stops every read that still runs, leaves the failure handler, then the members and the bank file go
// Leaf: ??1CBankFileAsync@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D6490, 524 bytes; stores the class table 0x0129B8D4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CCriticalSectionLock 0x00A62920, Release 0x00A62960, Lock 0x00A62980 and its destructor 0x00A629A0, CBankFileAsyncData::Abort 0x009D6350, the tree's _Rebalance_for_erase
//   0x0042A34E and _M_erase 0x009D7430, the list's clear 0x009D7DB0, CLoadingMemoryFailureHandler::UnregisterBank 0x009D5A30, free 0x00BFEA14, operator delete 0x00BFE9BC, ~CBankFile 0x009CE180,
//   Sleep, DeleteCriticalSection.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANK_DISCARD_PASS33
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#define FABLE_RETAIL_CBANKFILEASYNCDATA_ABORT
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_UI_SET_ERASE_POSITION_PASS30
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsync.h"
#include "engine/CCriticalSectionLock.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* section);
class CLoadingMemoryFailureHandler {
public:
    void UnregisterBank(CBankFileAsync* bank);   // 0x009D5A30
};

CBankFileAsync::~CBankFileAsync()
{
    CCriticalSectionLock lock(CriticalSection, false);
    while (AsyncDataInstances.size() != 0) {
        std::set<CBankFileAsyncData*>::iterator first = AsyncDataInstances.begin();
        if ((*first)->Abort()) {
            AsyncDataInstances.erase(first);
        } else {
            lock.Release();
            Sleep(10);
            lock.Lock();
        }
    }
    lock.Release();
    if (MemoryFailureHandler.Data)
        MemoryFailureHandler->UnregisterBank(this);
    DeleteCriticalSection(&CriticalSection);
}
