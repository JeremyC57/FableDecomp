// CCountedPointer<CAtmosProcess>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (CAtmosProcess*)data`, null-guarded
// Leaf: ?DeleteData@?$CCountedPointer@VCAtmosProcess@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004A9B50, 23 bytes: `push esi; mov esi,ecx; test esi,esi; je; call 0x006B1550; push esi; call operator delete; add esp,4; pop esi; ret`
//   -- a static __fastcall member (data in ecx); nothing calls it: its address is stored as the count block's DeleteFunc by Reset<CAtmosProcess>.
// Names (agent DEF72, 2026-12-09, run ccatm; F-DEF71-1): the self was the generated extern "C" @OnDie@4 over a row-local stand-in (catalog label
//   CTCMapwho::OnDie, propagated). Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@VCAtmosProcess@@@@SIXPAX@Z; T from the callee, the landed
//   ~CAtmosProcess 0x006B1550 (its row proves the identity: CWorld::PostInit stores this deleter for CWorld +0x24 PAtmosProcessor).
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) on the non-polymorphic CAtmosProcess, whose destructor 0x006B1550 is out of
//   line; the explicit instantiation emits the COMDAT (form of the landed 0x0041BD80 / 0x00403600). Bytes unchanged.
#include "engine/CAtmosProcess.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CAtmosProcess>::DeleteData(void*);
