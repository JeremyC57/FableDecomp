// CDynamicOutputPin::~CDynamicOutputPin() -- DirectShow BaseClasses amfilter.cpp: close the unblock and the notify-caller events, then m_BlockStateLock's ~CCritSec (DeleteCriticalSection) and the CBasePin base destructor
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??1CDynamicOutputPin@@UAE@XZ -- 88 bytes verified against Fable.exe 0x00CA9690
// Leaf: ??1CDynamicOutputPin@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CA9690, 88 bytes, thiscall, tail `jmp ~CBasePin`; CloseHandle / DeleteCriticalSection
//   through the KERNEL32 IAT (0x0143FE30 / 0x0143FDE4), the CloseHandle pointer cached in edi.
// Identity (proven): stores CDynamicOutputPin's four vtables (primary 0x012BF7A8, IPin 0x012BF760, IQualityControl 0x012BF748,
//   IPinFlowControl 0x012BF738) -- the same four its constructors 0x00CAB7CC / 0x00CAC35C store (landed CDynamicOutputPin rows
//   0x00CA9820 / 0x00CA9700 / 0x00CAC920 name the vtable and layout); sole caller is the primary vtable's slot-3 virtual
//   destructor entry 0x00CAB750 (the `??_G`); the body is amfilter.cpp's ~CDynamicOutputPin verbatim (two null-tested
//   EXECUTE_ASSERT(::CloseHandle(...)) on m_hUnblockOutputPinEvent +0xbc and m_hNotifyCallerPinBlockedEvent +0xc0), then the
//   wxutil.h ~CCritSec of m_BlockStateLock +0xa4, CBaseOutputPin's implicit destructor, ~CBasePin 0x00CA7C80 (landed
//   ??1CBasePin@@UAE@XZ). The strmbase TU has no RTTI and the PDB name sets carry no strmbase symbols: names are the DX9 SDK
//   BaseClasses source's. The catalog label "~CPatchTesselationEdgeStrip" is propagated.
// Shape: the four vptr stores sit between the first load and its branch (VC7.1 schedules the novtable chain's stores early).
// Layout: engine/CDynamicOutputPin.h, opt-ins FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23 and FABLE_RETAIL_STRMBASE_TABLES (~CCritSec, the abstract bases AM_NOVTABLE).
// Class, amfilter.h: CBaseOutputPin, then IPinFlowControl (+0xA0; slot 3 Block(dwBlockFlags, hEvent)). Primary slots of its own: 23 StartUsingOutputPin,
//   24 StopUsingOutputPin, 25 StreamingThreadUsingOutputPin. QueryInterface, AddRef and Release are DECLARE_IUNKNOWN (forwarded to the owner).
//   Members: m_BlockStateLock +0xA4, m_hUnblockOutputPinEvent +0xBC, m_hNotifyCallerPinBlockedEvent +0xC0, m_BlockState +0xC4 (NOT_BLOCKED, PENDING, BLOCKED),
//   m_dwBlockCallerThreadID +0xC8, m_dwNumOutstandingOutputPinUsers +0xCC, m_hStopEvent +0xD0, m_pGraphConfig +0xD4, m_bPinUsesReadOnlyAllocator +0xD8.
//   Protected: SynchronousBlockOutputPin 0x00CAC400, AsynchronousBlockOutputPin(hNotifyCallerPinBlockedEvent) 0x00CAB870, UnblockOutputPin 0x00CA9860,
//   BlockOutputPin 0x00CA9820, ResetBlockState, ChangeMediaTypeHelper(pmt) 0x00CA9B70. Public beside the header's: ChangeMediaType(pmt), DynamicReconnect(pmt).
#define FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CDynamicOutputPin.h"
typedef void* HANDLE;
extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE hObject);                       // IAT 0x0143FE30
#define EXECUTE_ASSERT(_x_) ((void)(_x_))

CDynamicOutputPin::~CDynamicOutputPin()
{
    if(0 != m_hUnblockOutputPinEvent) {
        // This call should not fail because we have access to m_hUnblockOutputPinEvent
        // and m_hUnblockOutputPinEvent is a valid event.
        EXECUTE_ASSERT(::CloseHandle(m_hUnblockOutputPinEvent));
    }

    if(0 != m_hNotifyCallerPinBlockedEvent) {
        // This call should not fail because we have access to m_hNotifyCallerPinBlockedEvent
        // and m_hNotifyCallerPinBlockedEvent is a valid event.
        EXECUTE_ASSERT(::CloseHandle(m_hNotifyCallerPinBlockedEvent));
    }
}