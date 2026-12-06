// CWorld::EAControlledCreatureDefault(const CGameEvent* event) -- game-event action: put the event player back into the default
//   control-creature mode, unless the creature is missing or dead or that mode is already current
// Leaf: ?EAControlledCreatureDefault@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006298F0, 64 bytes, thiscall `ret 4`: GetPlayer 0x0049D850 (kept in esi), GetPControlledCreature
//   0x00487DC0, the null test and the Dead bit (+0x91 bit 0), GetCurrentMode 0x00633BE0 compared with 1, then AddMode(1, true) 0x006345C0.
// Identity: Ego_r.pdb + FableWin.pdb ?EAControlledCreatureDefault@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch
//   initialiser 0x0121B9B0 binds it (reloc_bindings.tsv). 1 = PLAYER_MODE_CONTROL_CREATURE (engine/EPlayerMode.h).
// Callees (bound): ?GetPlayer@CWorld@@IAEPAVCPlayer@@K@Z, ?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ,
//   ?GetCurrentMode@CPlayer@@QBE?AW4EPlayerMode@@XZ, ?AddMode@CPlayer@@QAEXW4EPlayerMode@@_N@Z.
// Model: engine/CWorld.h (_EVENTACTIONS GetPlayer, _EVENTDISPATCH), engine/CPlayer.h, engine/CGameEvent.h GetPlayerNumber, engine/CThing.h IsDead.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAControlledCreatureDefault(const CGameEvent* event)
{
    CPlayer* player = GetPlayer(event->GetPlayerNumber());
    CThingPlayerCreature* hero = player->GetPControlledCreature();
    if (hero && !hero->IsDead() && player->GetCurrentMode() != PLAYER_MODE_CONTROL_CREATURE)
        player->AddMode(PLAYER_MODE_CONTROL_CREATURE, true);
}