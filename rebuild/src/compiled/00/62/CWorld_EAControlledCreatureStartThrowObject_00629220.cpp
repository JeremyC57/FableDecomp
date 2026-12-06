// CWorld::EAControlledCreatureStartThrowObject(const CGameEvent* event) -- game-event action: the event player enters first-person mode (aiming the throw)
// Leaf: ?EAControlledCreatureStartThrowObject@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00629220, 28 bytes: `mov eax,[esp+4] ; movsx edx,byte ptr [eax+4] ; push edx ; call CWorld::GetPlayer 0x0049D850 ; push 0 ; push 10h ; mov ecx,eax ; call CPlayer::AddMode 0x006345C0 ; ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ?EAControlledCreatureStartThrowObject@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch initialiser 0x0121B9B0 binds this spelling
//   (rebuild/oracles/reloc_bindings.tsv).
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::AddMode(EPlayerMode, bool) 0x006345C0 (?AddMode@CPlayer@@QAEXW4EPlayerMode@@_N@Z, both PDBs;
//   bound). 0x10 = PLAYER_MODE_FIRST_PERSON (engine/EPlayerMode.h, the PDB enum).
// Byte-identical to EAFirstPersonViewStart 0x00629280 (the same AddMode); each is its own EventDispatch entry, bound by name in 0x0121B9B0.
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
// Shape: the player is fetched into a local before the mode call (GetPlayer is called before the mode arguments are pushed).

void CWorld::EAControlledCreatureStartThrowObject(const CGameEvent* event)
{
    CPlayer* player = GetPlayer(event->GetPlayerNumber());
    player->AddMode(PLAYER_MODE_FIRST_PERSON, false);
}