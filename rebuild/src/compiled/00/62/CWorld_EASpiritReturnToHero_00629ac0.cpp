// CWorld::EASpiritReturnToHero(const CGameEvent* event) -- game-event action: the event player's live controlled creature (the spirit) takes
//   a CCreatureAction_SpiritReturnToHero action
// Leaf: ?EASpiritReturnToHero@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00629AC0, 80 bytes, thiscall `ret 4`, a 0xA8-byte frame for the action temporary: GetPlayer 0x0049D850,
//   GetPControlledCreature 0x00487DC0, the null and Dead-bit tests, CCreatureAction_SpiritReturnToHero(CThingCreatureBase&) 0x00854660 on the
//   frame, CThingCreatureBase::SetCurrentAction(const CCreatureActionBase&) 0x006644F0, then ~CCreatureActionBase 0x00693EF0 (the class's
//   implicit destructor, inline).
// Identity: Ego_r.pdb + FableWin.pdb ?EASpiritReturnToHero@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch
//   initialiser 0x0121B9B0 binds it (reloc_bindings.tsv). Callees bound: ??0CCreatureAction_SpiritReturnToHero@@QAE@AAVCThingCreatureBase@@@Z,
//   ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z, ??1CCreatureActionBase@@UAE@XZ.
// Model: engine/CWorld.h, engine/CPlayer.h, engine/CGameEvent.h, engine/CThingCreatureBase.h SetCurrentAction, engine/CCreatureActionBase.h,
//   engine/CCreatureAction_SpiritReturnToHero.h (_VIRTUAL_MODEL) with the new nested declaration-only opt-in _CTOR.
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
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_SPIRITRETURNTOHERO_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SPIRITRETURNTOHERO_CTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SpiritReturnToHero.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EASpiritReturnToHero(const CGameEvent* event)
{
    CThingPlayerCreature* spirit = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    if (spirit && !spirit->IsDead())
        spirit->SetCurrentAction(CCreatureAction_SpiritReturnToHero(*spirit));
}