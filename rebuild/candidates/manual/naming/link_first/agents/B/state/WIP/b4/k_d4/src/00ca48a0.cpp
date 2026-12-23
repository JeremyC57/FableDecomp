// CAutoLock::CAutoLock(CCritSec* plock) -- DirectShow base classes (strmbase wxutil.h): remember the critical section and enter it
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??0CAutoLock@@QAE@PAVCCritSec@@@Z -- 22 bytes verified against Fable.exe 0x00CA48A0
// Leaf: ??0CAutoLock@@QAE@PAVCCritSec@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA48A0, 22 bytes (+10 int3), __fastcall, `ret 4`, returns `this`.
// Identity: the body is strmbase's inline `CAutoLock(CCritSec* plock) { m_pLock = plock; m_pLock->Lock(); }` with
//   CCritSec::Lock = EnterCriticalSection(&m_CritSec) (IAT 0x0143FE0C), emitted out of line in the strmbase TU; its one
//   caller is 0x00CA7299 in the DirectShow region (0x00CA4xxx-0x00CB0xxx; the landed CBaseFilter::SetSyncSource 0x00CA7680
//   and CBaseRenderer sources model the same inline CAutoLock). No PDB covers strmbase. Label correction: the catalog's
//   "_List_unchecked_const_iterator<...CPendingQuery...>" is propagated (an ABI-identical body).
// Callees: KERNEL32 EnterCriticalSection (IAT 0x0143FE0C, `call dword ptr [__imp]`).
// Layout: CAutoLock { CCritSec* m_pLock; } (4 bytes); CCritSec { CRITICAL_SECTION m_CritSec; } (release build).
// TU: inline in wxutil.h; retail expands it except in its one caller, CRendererInputPin::Receive 0x00CA7210, whose unit emits it. That row is included below with no code of its
//   own here (Option S).
#include "../src/compiled/00/ca/CRendererInputPin_Receive_00ca7210.cpp"
