// CWorld::EAUpdateFrame(const CGameEvent* event) -- game-event action: run one world frame update
// Leaf: ?EAUpdateFrame@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00629270, 8 bytes: `call CWorld::UpdateFrame 0x004A5A40 ; ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ?EAUpdateFrame@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch initialiser 0x0121B9B0 binds this spelling
//   (rebuild/oracles/reloc_bindings.tsv).
// Callee: CWorld::UpdateFrame() 0x004A5A40 (?UpdateFrame@CWorld@@IAEXXZ, protected, Ego_r.pdb 0x004AF3D0 + FableWin.pdb 0x01B4F540).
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
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAUpdateFrame(const CGameEvent* event)
{
    UpdateFrame();
}