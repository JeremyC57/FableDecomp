// CAIStateGroup_KidPlayHopscotch::Cleanup() -- while the hopscotch marker is alive: free its action point if the kid
// Leaf: ?Cleanup@CAIStateGroup_KidPlayHopscotch@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009415B0, length 222 bytes (+ int3 padding). Vtable slot 9.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (marker pointer at +0x15, three times), CVectorMap::LowerBound
// @ 0x0040F020 (inlined GetInterface, 0x2d = bit 13 of +0x24), CTCUserActionPointBase::IsActionPointFree
// @ 0x007FEBF0, the action point's release(slot) @ 0x007FEF40 (manifest label
// CTCCameraPointScriptedSpline::EditCyclePreviousKeyCamera propagated), CAIStateGroupBase::GetPWorld @ 0x008FCFC0
// (twice), CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<IsOfType, IsOriginatedByThing>> @ 0x0090DEE0,
// CMessageEventManager::RemoveMessage @ 0x00493B5B.
// Shape: inlined IS_THING_ALIVE on the unaligned marker pointer (pack(1): the bool at +0x14 precedes it, as in the
// landed OnActivate 0x00941550); the action-point lookup result used unconditionally (esi); the filter chain
// `IsOfType(0x18) && IsOriginatedByThing(creature)` built in the frame with the UID filter's constructor inline
// here (two dword copies); the manager is re-fetched through GetPWorld for the remove.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER_CONST
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29            // filters IsOfType / IsOriginatedByThing: operator() declared only (0x006AF1C0 / 0x006AF200)
#define FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29      // filter IsTargettedAtThing: operator() declared only (0x006AF1E0)
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_INLINE  // expanded in this TU (0x0094163A)
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL   // the IsTargettedAtThing ctor declared only (home 0x006AF290)
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE  // the member template's body visible, called out of line
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/EAIAction.h"
#include "engine/EMessageEventType.h"
class CMessageEvent;
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CAIStateGroup_KidPlayHopscotch.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/ThingAlive.h"
void CAIStateGroup_KidPlayHopscotch::Cleanup()
{
    if (IS_THING_ALIVE(PHopscotchBoard)) {
        CTCSingleUserActionPoints* points;
        PHopscotchBoard->GetTC(&points);
        if (!points->IsActionPointFree())
            points->SetActionPointAsFree(HopscotchStartIndex);
        const CMessageEvent* event = GetWorld().GetMessageEventManager().FindMostRecentMessage(
            GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_HOPSCOTCH_PLAYING), CMessageEventFilter_IsOriginatedByThing(GetCreature())));
        if (event)
            GetWorld().GetMessageEventManager().RemoveMessage(event);
    }
}
