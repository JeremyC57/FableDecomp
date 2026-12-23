// CAutoLock::~CAutoLock() -- DirectShow base classes (strmbase wxutil.h): leave the critical section the constructor entered
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??1CAutoLock@@QAE@XZ -- 10 bytes verified against Fable.exe 0x00CA48C0
// Leaf: ??1CAutoLock@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA48C0, 10 bytes, __thiscall, returns void.
// Library: DirectShow base classes (strmbase wxutil.h); no PDB covers strmbase.
// Identity: the body is strmbase's inline `~CAutoLock() { m_pLock->Unlock(); }` with CCritSec::Unlock =
//   LeaveCriticalSection(&m_CritSec) (IAT 0x0143FE10). It lies next to the constructor 0x00CA48A0. Was ~CScopedSectionLock, a descriptive name.
// Layout: CAutoLock { CCritSec* m_pLock; } (4 bytes); CCritSec { CRITICAL_SECTION m_CritSec; } (release build).
// TU: inline in wxutil.h; retail expands it in the functions themselves and calls it from their unwind funclets (0x01216AD0, 0x01216D00).
//   CBaseRenderer::GetPin 0x00CA6A30 is such a function. That row is included below with no code of its own here (Option S).
#include "../src/compiled/00/ca/unattributed_GetOrCreateStateGroup00ca6a30_00ca6a30.cpp"
