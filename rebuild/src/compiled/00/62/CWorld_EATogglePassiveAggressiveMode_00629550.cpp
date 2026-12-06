// CWorld::EATogglePassiveAggressiveMode(const CGameEvent* event) -- game-event action: toggle the event player's aggressive mode
// Leaf: ?EATogglePassiveAggressiveMode@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00629550, 24 bytes: `mov eax,[esp+4] ; movsx edx,byte ptr [eax+4] ; push edx ; call CWorld::GetPlayer 0x0049D850 ; mov ecx,eax ; call CPlayer::ToggleAggressiveMode 0x00487E90 ; ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ?EATogglePassiveAggressiveMode@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch initialiser 0x0121B9B0 binds this spelling
//   (rebuild/oracles/reloc_bindings.tsv).
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::ToggleAggressiveMode() 0x00487E90 (?ToggleAggressiveMode@CPlayer@@QAEXXZ, Ego_r.pdb 0x00493730
//   + FableWin.pdb 0x01AD0810; engine/CPlayer.h FABLE_RETAIL_CPLAYER_AGGRESSIVEMODE).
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
#define FABLE_RETAIL_CPLAYER_AGGRESSIVEMODE
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EATogglePassiveAggressiveMode(const CGameEvent* event)
{
    GetPlayer(event->GetPlayerNumber())->ToggleAggressiveMode();
}