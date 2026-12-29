// CAIStateGroup_HoverHornetQueenTakeDamage::FindHitEvent() -- look in the queen's entity-event component for a
// ranged hit (flagging bIsRangeAttack) or else a melee hit created after the last handled hit frame + 2.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095A7D0, length 188 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x004365B0 (inlined GetInterface, 0x42 = CTCEntityEvents, bit 2 of +0x28),
// CTCEntityEvents::GetEvent<const CEventHitBy, CFilter_Bind2<CIsHitEventHitByRanged, CIsEventCreatedAfter>>
// @ 0x0095C680 and the melee instantiation @ 0x0095C720 (the manifest labels both with the melee filter).
// Shape: bIsRangeAttack (+0x1d, PDB) cleared first; each query builds the filter chain `HitBy() &&
// CreatedAfter(FrameOfLastHit + 2)` in the frame (the empty hit-kind filter in the high byte of a slot, the
// frame filter at +0xc, the Bind2 pair at +0x14) and shares one out-pointer slot; `return bIsRangeAttack = true`.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
// Leaf: ?FindHitEvent@CAIStateGroup_HoverHornetQueenTakeDamage@@QAE_NXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEENTAKEDAMAGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEENTAKEDAMAGE_FINDHITEVENT
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_HoverHornetQueenTakeDamage.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CTCEntityEvents.h"

bool CAIStateGroup_HoverHornetQueenTakeDamage::FindHitEvent()
{
    using namespace NEntityEvents;
    bIsRangeAttack = false;
    const CTCEntityEvents* events;
    if (GetCreature().PeekTC(TCI_ENTITY_EVENTS, &events)) {
        const CEventHitBy* hit;
        if (events->GetEvent(&hit, GFFilter_Bind2(CIsHitEventHitByShot(), CIsEventCreatedAfter(FrameOfLastHit + 2))))
            return bIsRangeAttack = true;
        if (events->GetEvent(&hit, GFFilter_Bind2(CIsHitEventHitByMelee(), CIsEventCreatedAfter(FrameOfLastHit + 2))))
            return true;
    }
    return false;
}
