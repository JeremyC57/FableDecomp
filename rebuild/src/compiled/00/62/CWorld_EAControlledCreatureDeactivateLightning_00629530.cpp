// CWorld::EAControlledCreatureDeactivateLightning(const CGameEvent* event) -- game-event action: the event player leaves lightning mode
// Leaf: ?EAControlledCreatureDeactivateLightning@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00629530, 29 bytes: `mov eax,[esp+4] ; movsx edx,byte ptr [eax+4] ; push edx ; call CWorld::GetPlayer 0x0049D850 ; mov dword ptr [esp+4],28h ; mov ecx,eax ; jmp CPlayer::RemoveMode 0x00634190` (the event slot reused for the mode).
// Identity: Ego_r.pdb + FableWin.pdb ?EAControlledCreatureDeactivateLightning@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch initialiser 0x0121B9B0 binds this spelling
//   (rebuild/oracles/reloc_bindings.tsv).
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::RemoveMode(EPlayerMode) 0x00634190 (?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z, both PDBs; bound).
//   0x28 = PLAYER_MODE_LIGHTNING.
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
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
// Shape: the player is fetched into a local before the mode call (GetPlayer is called before the mode arguments are pushed; the call
//   becomes a tail jump reusing the event slot).

void CWorld::EAControlledCreatureDeactivateLightning(const CGameEvent* event)
{
    CPlayer* player = GetPlayer(event->GetPlayerNumber());
    player->RemoveMode(PLAYER_MODE_LIGHTNING);
}