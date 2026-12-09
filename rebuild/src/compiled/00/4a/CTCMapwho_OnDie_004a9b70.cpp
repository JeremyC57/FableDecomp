// CCountedPointer<CScriptInfoManager>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (CScriptInfoManager*)data`, null-guarded
// Leaf: ?DeleteData@?$CCountedPointer@VCScriptInfoManager@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004A9B70, 23 bytes: `push esi; mov esi,ecx; test esi,esi; je; call 0x00CB5B90; push esi; call operator delete; add esp,4; pop esi; ret`
//   -- a static __fastcall member (data in ecx); nothing calls it: its address is stored as the count block's DeleteFunc by Reset<CScriptInfoManager> 0x004AB370.
// Names (agent DEF72, 2026-12-09, run ccsim; F-DEF71-1): the self was the generated extern "C" @OnDie@4 over a row-local stand-in (catalog label
//   CTCMapwho::OnDie, propagated). Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@VCScriptInfoManager@@@@SIXPAX@Z; T from the Reset that
//   stores it: the table binds 0x004AB370 as Reset<CScriptInfoManager> (witness CWorld::PostInit 0x004A6550, CWorld +0x58 PScriptInfoManager).
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) on the non-polymorphic engine/CScriptInfoManager.h, whose destructor
//   0x00CB5B90 is out of line; the explicit instantiation emits the COMDAT (form of the landed 0x0041BD80). Bytes unchanged.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CScriptInfoManager.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CScriptInfoManager>::DeleteData(void*);
