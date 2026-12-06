// CWorld::LEASetEditorMode(const CGameEvent*) -- local game-event action: empty in the retail build
// Leaf: ?LEASetEditorMode@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe @ 0x0085CB80, 3 bytes (`ret 4`, thiscall, the event unused).
// Identity: Ego_r.pdb + FableWin.pdb ?LEASetEditorMode@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch
//   initialiser 0x0121B9B0 binds this spelling (reloc_bindings.tsv).
// Model: engine/CWorld.h FABLE_RETAIL_CWORLD + _EVENTACTIONS + _EVENTDISPATCH (the declaration, as that initialiser includes it).
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#include "engine/CWorld.h"

void CWorld::LEASetEditorMode(const CGameEvent* event)
{
}