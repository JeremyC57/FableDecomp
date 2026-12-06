// CWorld::EAControlledCreatureGiveItemToTarget(const CGameEvent* event) -- if the event's player controls a live creature whose targeted
// thing is alive, talkable and in talking range, and the creature carries an item in its primary slot, sets it an action that gives that
// item to the targeted thing
// Leaf: ?EAControlledCreatureGiveItemToTarget@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062A7F0, 289 bytes, `ret 4`. Speed TU (the CWorld EA handlers); the form of the landed siblings
//   CWorld::EAControlledCreatureTalk 0x0062A920 / EAControlledCreatureLearnExpression 0x0062A9C0, with the const PeekTC (retail calls the const
//   CVectorMap::LowerBound 0x004365B0, and leaves the out pointer unset when the component is absent: `mov esi,[esp+0Ch]` of an uninitialised local).
// Name: Ego_r.pdb / FableWin.pdb ?EAControlledCreatureGiveItemToTarget@CWorld@@QAEXPBVCGameEvent@@@Z (engine/CWorld.h EVENTACTIONS).
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::GetPControlledCreature 0x00487DC0, the inline IsDead (+0x91 bit 0) of the creature and of the
//   target; CThing::PeekTC(TCI_TARGETING, &targeting) (UsingComponents bit 8 `test bl,ah`) and PeekTC(TCI_CARRYING = 70, &carrying) (`test byte
//   [edi+28h],40h`), each with the const LowerBound 0x004365B0; CTCTargetingBase slot 33 GetPTargetedThing (+0x84),
//   ?IsTargetedThingOfType@CTCTargetingBase@@QBE_NW4ETargetingType@@@Z 0x007F5A70 (TARGETING_TALKABLE 2), slot 38 IsTargetedThingInRange(2)
//   (+0x98); ?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ 0x006A1440, ?IsPrimarySlotFree@CTCCarrying@@QBE_NXZ 0x006A1270;
//   ??0CCreatureAction_GiveItemToThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@1@Z 0x0062D9E0 (engine/CCreatureAction_GiveItemToThing.h
//   FABLE_RETAIL_CCREATUREACTION_GIVEITEMTOTHING_CTOR), CThingCreatureBase::SetCurrentAction 0x006644F0, and the temporary's compiler-generated
//   destructor ??1CCreatureAction_GiveItemToThing@@UAE@XZ, out of line at 0x00628EE0 (sizeof 0xB8).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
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
#define FABLE_RETAIL_CTCTARGETINGBASE_OFTYPE
#define FABLE_RETAIL_CTCCARRYING_PLAYERHIT_PASS26   // declares ?IsPrimarySlotFree@CTCCarrying@@QBE_NXZ (0x006A1270)
#define FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#define FABLE_RETAIL_CCREATUREACTION_GIVEITEMTOTHING_CTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ETargetingType.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_GiveItemToThing.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAControlledCreatureGiveItemToTarget(const CGameEvent* event)
{
    CThingPlayerCreature* creature = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    if (creature && !creature->IsDead()) {
        const CTCTargetingBase* targeting;
        creature->PeekTC(TCI_TARGETING, &targeting);
        CThing* target = targeting->GetPTargetedThing();
        if (target && !target->IsDead() && targeting->IsTargetedThingOfType(TARGETING_TALKABLE) && targeting->IsTargetedThingInRange(2)) {
            const CTCCarrying* carrying;
            creature->PeekTC(TCI_CARRYING, &carrying);
            CThing* item = carrying->GetThingInPrimarySlot();
            if (!carrying->IsPrimarySlotFree() && item)
                creature->SetCurrentAction(CCreatureAction_GiveItemToThing(*creature, *target, *item));
        }
    }
}