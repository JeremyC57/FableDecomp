// CDynamicOutputPin::StartUsingOutputPin() -- DirectShow BaseClasses amfilter.cpp: under m_BlockStateLock, while the pin is BLOCKED drop the lock and wait for the unblock or the stop event (VFW_E_STATE_CHANGED on stop, AmGetLastErrorToHResult on WAIT_FAILED, E_UNEXPECTED otherwise); then count one more output-pin user
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?StartUsingOutputPin@CDynamicOutputPin@@UAEJXZ -- 282 bytes verified against Fable.exe 0x00CA98E0
// Leaf: ?StartUsingOutputPin@CDynamicOutputPin@@UAEJXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA98E0, thiscall (virtual: amfilter.h overrides of CBasePin / CBaseOutputPin virtuals).
// Identity (vendor naming V2, proven): CDynamicOutputPin::StartUsingOutputPin (amfilter.cpp body: CAutoLock on m_BlockStateLock, the BLOCKED wait loop on {m_hUnblockOutputPinEvent, m_hStopEvent}, m_dwNumOutstandingOutputPinUsers++); V1 LABELS (strmbase vtable slot + amfilter.h declaration order) name 0x00CA98E0 the same.
//   Was ?WaitForAsyncCompletion@CAudioThreadOwner_00ca98e0@@QAEJXZ (a propagated / descriptive stand-in; the body was already the SDK member's).
//   The class, the lock and CAutoLock are the shared model of engine/CDynamicOutputPin.h: amfilter.h names at the landed offsets (m_Connected +0x18, m_bRunTimeError +0x24, m_pAllocator +0x98, m_BlockStateLock +0xa4,
//   m_hUnblockOutputPinEvent +0xbc, m_hNotifyCallerPinBlockedEvent +0xc0, m_BlockState +0xc4, m_dwBlockCallerThreadID +0xc8,
//   m_dwNumOutstandingOutputPinUsers +0xcc, m_hStopEvent +0xd0, m_pGraphConfig +0xd4).
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "rebuild_abi.h"
#include "engine/CDynamicOutputPin.h"
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForMultipleObjects(unsigned long nCount, void* const* lpHandles, int bWaitAll, unsigned long dwMilliseconds);
long __stdcall AmGetLastErrorToHResult();        // 0x00CB0BC0 (wxutil.cpp)
#define WAIT_OBJECT_0 0
#define WAIT_FAILED 0xffffffff
#define INFINITE 0xffffffff
#define FALSE 0
#define E_UNEXPECTED ((long)0x8000ffffL)
#define VFW_E_STATE_CHANGED ((long)0x80040223L)

long CDynamicOutputPin::StartUsingOutputPin()
{
    CAutoLock alBlockStateLock(&m_BlockStateLock);
    while (m_BlockState == BLOCKED) {
        m_BlockStateLock.Unlock();
        void* hWaitEvents[2] = { m_hUnblockOutputPinEvent, m_hStopEvent };
        unsigned long dwReturnValue = WaitForMultipleObjects(2, hWaitEvents, FALSE, INFINITE);
        m_BlockStateLock.Lock();
        switch (dwReturnValue) {
        case WAIT_OBJECT_0:
            break;
        case WAIT_OBJECT_0 + 1:
            return VFW_E_STATE_CHANGED;
        case WAIT_FAILED:
            return AmGetLastErrorToHResult();
        default:
            return E_UNEXPECTED;
        }
    }
    m_dwNumOutstandingOutputPinUsers++;
    return S_OK;
}
