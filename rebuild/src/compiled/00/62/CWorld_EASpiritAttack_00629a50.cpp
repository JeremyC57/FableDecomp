// CWorld::EASpiritAttack(const CGameEvent* event) -- if the event's player controls a live creature (the spirit), sets it a spirit-attack action
// Leaf: ?EASpiritAttack@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00629A50, 104 bytes, `ret 4`. Speed TU (the CWorld EA handlers). The form of the landed sibling
//   CWorld::EASpiritReturnToHero 0x00629AC0.
// Name: Ego_r.pdb / FableWin.pdb ?EASpiritAttack@CWorld@@QAEXPBVCGameEvent@@@Z (engine/CWorld.h EVENTACTIONS).
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::GetPControlledCreature 0x00487DC0, the inline IsDead (+0x91 bit 0),
//   ??0CCreatureAction_SpiritAttack@@QAE@AAVCThingCreatureBase@@@Z 0x008546C0 (agent BEH4 run ctorref, landed after worktree 4ee81c6689: graded
//   with repo HEAD's engine/CCreatureAction_SpiritAttack.h and CCreatureActionBase.h in the overlay), CThingCreatureBase::SetCurrentAction
//   0x006644F0, then the temporary's implicit destructor inline: ~CIntelligentPointer 0x00A01C10 on PParticleEmitter +0xB0 / PTarget +0xA8 and
//   ~CCreatureActionBase 0x00693EF0.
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
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_TYPED
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_PERFORMACTION
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_CTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SpiritAttack.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EASpiritAttack(const CGameEvent* event)
{
    CThingPlayerCreature* spirit = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    if (spirit && !spirit->IsDead())
        spirit->SetCurrentAction(CCreatureAction_SpiritAttack(*spirit));
}