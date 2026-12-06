// CWorld::EAApplyAllScriptedMapBrushes(const CGameEvent*) -- game-event action: empty in the retail build
// Leaf: ?EAApplyAllScriptedMapBrushes@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe @ 0x00629210, 3 bytes (`ret 4`, thiscall, the event unused).
// Identity: Ego_r.pdb + FableWin.pdb ?EAApplyAllScriptedMapBrushes@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch
//   initialiser 0x0121B9B0 binds this spelling (reloc_bindings.tsv).
// Model: engine/CWorld.h FABLE_RETAIL_CWORLD + _EVENTACTIONS + _EVENTDISPATCH (the declaration, as that initialiser includes it).
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#include "engine/CWorld.h"

void CWorld::EAApplyAllScriptedMapBrushes(const CGameEvent* event)
{
}