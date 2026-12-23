// CDynamicOutputPin constructor, not CEngineScreenEffectRenderer::Initialize.
// Leaf: ??0CDynamicOutputPin@@QAE@PAGPAVCBaseFilter@@PAVCCritSec@@PAJPBG@Z
// Flags: /O2 /Oy /W3 /GX
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??0CDynamicOutputPin@@QAE@PAGPAVCBaseFilter@@PAVCCritSec@@PAJPBG@Z -- 241 bytes verified against Fable.exe 0x00CAC300
// Layout: engine/CDynamicOutputPin.h, opt-ins FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23, FABLE_RETAIL_STRMBASE_TABLES and FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
//   (CBasePin 0x98, CBaseOutputPin 0xA0, sizeof 0xE0). CBaseObject has no fields in a release build: the object name and the cookie are debug only.
// Expanded here: the CBaseOutputPin constructor of the same overload, CCritSec(), Initialize 0x00CA9720 and SetReconnectWhenActive.
// Vtables: 26 primary, 18 IPin, 5 IQualityControl and 4 IPinFlowControl slots.
// B_SH_DSHOW_CTORS (2026-12-22): the object-name parameter is WCHAR*: this overload calls the WCHAR overload of CBasePin 0x00CAC070. Bytes unchanged.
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

CDynamicOutputPin::CDynamicOutputPin(unsigned short* pObjectName, CBaseFilter* pFilter, CCritSec* pLock, long* phr, const unsigned short* pName)
    : CBaseOutputPin(pObjectName, pFilter, pLock, phr, pName), m_hStopEvent(0), m_pGraphConfig(0), m_bPinUsesReadOnlyAllocator(0), m_BlockState(NOT_BLOCKED),
      m_hUnblockOutputPinEvent(0), m_hNotifyCallerPinBlockedEvent(0), m_dwBlockCallerThreadID(0), m_dwNumOutstandingOutputPinUsers(0)
{
    long hr = Initialize();
    if (FAILED(hr)) {
        *phr = hr;
        return;
    }
}
