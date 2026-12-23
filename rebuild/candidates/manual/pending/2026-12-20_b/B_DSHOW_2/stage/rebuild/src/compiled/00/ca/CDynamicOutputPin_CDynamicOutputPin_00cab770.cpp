// CDynamicOutputPin::CDynamicOutputPin(CHAR* pObjectName, CBaseFilter* pFilter, CCritSec* pLock, HRESULT* phr, const wchar_t* pName) -- DirectShow amfilter.cpp dynamic output pin constructor (CHAR object-name overload): CBaseOutputPin base (CBasePin PINDIR_OUTPUT, no allocator, no input pin), the block-state members cleared, the block-state lock built, then the inlined Initialize() creates the manual-reset, initially signalled unblock event (failure -> *phr = AmGetLastErrorToHResult()) and sets m_bCanReconnectWhenActive
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??0CDynamicOutputPin@@QAE@PADPAVCBaseFilter@@PAVCCritSec@@PAJPBG@Z -- 241 bytes verified against Fable.exe 0x00CAB770
// Leaf: ??0CDynamicOutputPin@@QAE@PADPAVCBaseFilter@@PAVCCritSec@@PAJPBG@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAB770, 241 bytes, `ret 14h`, EH frame (state 0 after the CBasePin base, 1 after
// m_BlockStateLock). Identity: it stores the CDynamicOutputPin vtables 0x012BF7A8 / 0x012BF760 / 0x012BF748 / 0x012BF738
// (+0 / +0xC / +0x10 / +0xA0), exactly as the landed TCHAR twin 0x00CAC300; the scalar deleting destructor of 0x012BF7A8 is
// 0x00CAB750. The only difference from 0x00CAC300 is the base call: the CHAR CBasePin constructor 0x00CAB370
// (landed CBasePin_CEntryConstructor_00cab370.cpp, CHAR* object name) instead of the TCHAR 0x00CAC070.
// Label correction: catalogued as "CParticleMorphs_Initialize" (propagated); no particle code is involved.
// Callees: CBasePin::CBasePin(CHAR*, ...) @ 0x00CAB370, InitializeCriticalSection (import 0x0143FEE4),
// CreateEventW (import 0x0143FDC8), AmGetLastErrorToHResult @ 0x00CB0BC0.
// Layout: engine/CDynamicOutputPin.h, opt-ins FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23, FABLE_RETAIL_STRMBASE_TABLES and FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
//   (CBasePin 0x98, CBaseOutputPin 0xA0, sizeof 0xE0). CBaseObject has no fields in a release build: the object name and the cookie are debug only.
// Expanded here: the CBaseOutputPin constructor of the same overload, CCritSec(), Initialize 0x00CA9720 and SetReconnectWhenActive.
// B_SH_DSHOW_CTORS (2026-12-22): the object-name parameter is CHAR*: this overload calls the CHAR overload of CBasePin 0x00CAB370. Bytes unchanged.
#define FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
#include "engine/CDynamicOutputPin.h"
extern "C" __declspec(dllimport) void* __stdcall CreateEventW(void* lpEventAttributes, int bManualReset, int bInitialState, const unsigned short* lpName);   // IAT 0x0143FDC8
long __stdcall AmGetLastErrorToHResult();                                                          // 0x00CB0BC0 (wxutil.cpp)
#define TRUE 1
#define FAILED(Status) ((long)(Status) < 0)

inline long CDynamicOutputPin::Initialize()
{
    m_hUnblockOutputPinEvent = CreateEventW(0, TRUE, TRUE, 0);
    if (0 == m_hUnblockOutputPinEvent)
        return AmGetLastErrorToHResult();
    SetReconnectWhenActive(true);
    return S_OK;
}

CDynamicOutputPin::CDynamicOutputPin(char* pObjectName, CBaseFilter* pFilter, CCritSec* pLock, long* phr, const unsigned short* pName)
    : CBaseOutputPin(pObjectName, pFilter, pLock, phr, pName), m_hStopEvent(0), m_pGraphConfig(0), m_bPinUsesReadOnlyAllocator(0), m_BlockState(NOT_BLOCKED),
      m_hUnblockOutputPinEvent(0), m_hNotifyCallerPinBlockedEvent(0), m_dwBlockCallerThreadID(0), m_dwNumOutstandingOutputPinUsers(0)
{
    long hr = Initialize();
    if (FAILED(hr)) {
        *phr = hr;
        return;
    }
}
