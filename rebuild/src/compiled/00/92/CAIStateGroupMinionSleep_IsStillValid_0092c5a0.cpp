// CAIStateGroup_MinionSleep::IsStillValid() const -- sleep goes on until the creature is attacked (when it belongs to a village), lies away from its bed, dies, is hit, or the bed is gone
// Leaf: ?IsStillValid@CAIStateGroup_MinionSleep@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092C5A0, length 404 bytes (+ int3 padding). FableWin.pdb: ai_state_group_minion_sleep.cpp, lines 180-215.
// Callees: LowerBound 0x0040F020 of the component map (interfaces 0x23 village member and 0x31 creature modes) and the const one 0x004365B0 (interface 0x42 entity events),
//   CTCVillageMember::GetPVillage 0x007EE540, CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&) 0x006AF290,
//   CAIStateGroupBase::PeekWorld 0x008FCFA0, CMessageEventManager::FindMostRecentMessage with the bound pair of filters 0x008D46D0,
//   CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 (GetType is slot 1 of the mode), CThing::GetPos 0x004C73D0, CTCEntityEvents::HasEventOfType 0x00811340,
//   CBaseIntelligentPointer::GetPItem 0x00A01B50 (twice, IS_THING_ALIVE of the bed).
// Layout: the base CAIStateGroup_GoToBed has PBed +0x14 and BedPos +0x3C.
// Shape: the distance is taken in x and y only; the entity events are asked through a const thing, so their look-up is the const one.
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29
#define FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER_CONST
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT
#define FABLE_RETAIL_CAISTATEGROUP_GOTOBED
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSLEEP
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPE
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CWorld.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CAIStateGroup_MinionSleep.h"
#include "engine/ThingAlive.h"

bool CAIStateGroup_MinionSleep::IsStillValid() const
{
    CTCVillageMember* ptc_village_member;
    GetCreature().GetTC(&ptc_village_member);
    if (ptc_village_member->GetPVillage()) {
        if (PeekWorld().GetMessageEventManager().FindMostRecentMessage(
                GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_ATTACK), CMessageEventFilter_IsTargettedAtThing(GetCreature()))))
            return false;
    }
    CTCCreatureModeManager* ptc_modes;
    GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &ptc_modes);
    if (ptc_modes->GetCurrentMode().GetType() == NCreatureMode::MODE_SLEEP_BED) {
        const C3DVector& pos = GetCreature().GetPos();
        float dx = BedPos.X - pos.X;
        float dy = BedPos.Y - pos.Y;
        if ((float)sqrt(dy * dy + dx * dx) > 0.1f)
            return false;
    }
    const CThing& creature = GetCreature();
    const CTCEntityEvents* ptc_events;
    creature.PeekTC(TCI_ENTITY_EVENTS, &ptc_events);
    if (ptc_events->HasEventOfType(NEntityEvents::EVENT_DIED) || ptc_events->HasEventOfType(NEntityEvents::EVENT_HIT_BY))
        return false;
    return IS_THING_ALIVE(PBed);
}
