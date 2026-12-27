// CAIStateGroup_RecoverStealableItem::IsStillValid() const -- false when item recovery is switched off for the creature, or when it was hit, killed or kill-locked
// Leaf: ?IsStillValid@CAIStateGroup_RecoverStealableItem@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00965520, 279 bytes with the two switch tables. Slot 5 of class table 0x0128CC9C (RTTI .?AVCAIStateGroup_RecoverStealableItem@@).
// Name: Ego_r.pdb, FableWin.pdb, Ego_d.pdb. Callees: the component lookup CVectorMap::LowerBound 0x004365B0 (PeekTC, twice), CEventBase::GetType (slot 1).
// Class (account C, 2026-12-27): on the shared headers. Before, a local class derived from the state group and local models of the scratchpad and the events.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_EVENTS
#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBYSPECIALABILITY_TYPE
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBYSPECIALABILITY_ISABILITYAGGRESSIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_VIRTUALS
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_RecoverStealableItem.h"

typedef std::list<CCountedPointer<NEntityEvents::CEventBase> > CEventList;

bool CAIStateGroup_RecoverStealableItem::IsStillValid() const
{
    const CThingAICreature& creature = GetCreature();
    const CTCAIScratchpad* scratchpad;
    creature.PeekTC(TCI_AI_SCRATCHPAD, &scratchpad);
    if (!scratchpad->RecoverStealableItems) {
        NeedsCleanup = true;
        return false;
    }
    bool interrupted = false;
    const CTCEntityEvents* events;
    creature.PeekTC(TCI_ENTITY_EVENTS, &events);
    for (CEventList::const_iterator it = events->GetEvents().begin(); it != events->GetEvents().end(); ++it) {
        const NEntityEvents::CEventBase* event = it->Get();
        switch (event->GetType()) {
        case NEntityEvents::EVENT_HIT_BY:
        case NEntityEvents::EVENT_DIED:
        case NEntityEvents::EVENT_KILL_LOCKED:
            interrupted = true;
            break;
        case NEntityEvents::EVENT_HIT_BY_SPECIAL_ABILITY:
            if (static_cast<const NEntityEvents::CEventHitBySpecialAbility*>(event)->IsAbilityAggressive())
                interrupted = true;
            break;
        }
    }
    if (interrupted) {
        NeedsCleanup = true;
        return false;
    }
    return true;
}
