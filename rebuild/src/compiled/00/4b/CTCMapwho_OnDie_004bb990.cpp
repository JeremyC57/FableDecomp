// CCountedPointer<CGameScriptThingManager>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (CGameScriptThingManager*)data`, null-guarded
// Leaf: ?DeleteData@?$CCountedPointer@VCGameScriptThingManager@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BB990, 23 bytes: `push esi; mov esi,ecx; test esi,esi; je; call 0x004BB600; push esi; call operator delete; add esp,4; pop esi; ret`
//   -- a static __fastcall member (data in ecx); nothing calls it: its address is stored as the count block's DeleteFunc by Reset<CGameScriptThingManager>.
// Names (agent DEF72, 2026-12-09, run ccgst; F-DEF71-1): the self was the generated extern "C" @OnDie@4 over a row-local stand-in (catalog label
//   CTCMapwho::OnDie, propagated). Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@VCGameScriptThingManager@@@@SIXPAX@Z; T from the callee, the
//   landed ~CGameScriptThingManager 0x004BB600.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) on the non-polymorphic CGameScriptThingManager, whose destructor 0x004BB600 is out of
//   line; the explicit instantiation emits the COMDAT (form of the landed 0x0041BD80 / 0x00403600). Bytes unchanged.
class CGameScriptThingManager {                    // no shared header; only the out-of-line destructor matters here
public:
    ~CGameScriptThingManager();                    // 0x004BB600 ??1CGameScriptThingManager@@QAE@XZ (landed)
};
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CGameScriptThingManager>::DeleteData(void*);
