// CWorld::EAMoveHeroToRegion(const CGameEvent* event) -- game-event action: hand the event to HandleMoveHeroToRegionGameEvent
// Leaf: ?EAMoveHeroToRegion@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00629260, 5 bytes: `jmp CWorld::HandleMoveHeroToRegionGameEvent 0x0049EAF0` (this and the event slot passed through).
// Identity: Ego_r.pdb + FableWin.pdb ?EAMoveHeroToRegion@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch initialiser 0x0121B9B0 binds this spelling
//   (rebuild/oracles/reloc_bindings.tsv).
// Callee: CWorld::HandleMoveHeroToRegionGameEvent(const CGameEvent&) 0x0049EAF0 (?HandleMoveHeroToRegionGameEvent@CWorld@@QAEXABVCGameEvent@@@Z,
//   both PDBs; landed, bound).
// Model: engine/CWorld.h FABLE_RETAIL_CWORLD + _EVENTACTIONS (the protected GetPlayer 0x0049D850) + _EVENTDISPATCH (this declaration);
//   engine/CPlayer.h; engine/CGameEvent.h FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE (GetPlayerNumber, inline: `movsx edx,byte ptr [eax+4]`);
//   engine/EPlayerMode.h (the PDB enumerators).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CWORLD_MOVEHEROTOREGION
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAMoveHeroToRegion(const CGameEvent* event)
{
    HandleMoveHeroToRegionGameEvent(*event);
}