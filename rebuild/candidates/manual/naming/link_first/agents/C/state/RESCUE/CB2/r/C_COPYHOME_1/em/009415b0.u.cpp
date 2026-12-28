// CAIStateGroup_KidPlayHopscotch::Cleanup() -- while the hopscotch board is alive: give the kid's place on it free and withdraw the kid's own "hopscotch playing" message (type 0x18)
// Leaf: ?Cleanup@CAIStateGroup_KidPlayHopscotch@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009415B0, length 222 bytes (+ int3 padding). Vtable slot 9.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (PHopscotchBoard +0x15, three times), CVectorMap::LowerBound 0x0040F020 (GetTC,
//   expanded: key 0x2D = CTCSingleUserActionPoints, bit 13 of +0x24), CTCUserActionPointBase::IsActionPointFree 0x007FEBF0 and
//   SetActionPointAsFree 0x007FEF40, CAIStateGroupBase::GetWorld 0x008FCFC0 (twice),
//   CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<IsOfType, IsOriginatedByThing> > 0x0090DEE0 (the spelling of FableWin.pdb),
//   CMessageEventManager::RemoveMessage 0x00493B5B.
// Shape: IS_THING_ALIVE on the pointer at an odd address (the bool at +0x14 stands before it); the component is used without a test; the
//   constructor of CMessageEventFilter_IsOriginatedByThing that takes the id is inline in the header and expanded here (two dword copies).
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_INLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENT_ORIGINATOR_ORIGINAL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_INLINE
#include "fable_string.h"
#include "engine/EMessageEventType.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_KidPlayHopscotch.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"

void CAIStateGroup_KidPlayHopscotch::Cleanup()
{
    if (IS_THING_ALIVE(PHopscotchBoard)) {
        CTCSingleUserActionPoints* ptc_action_points;
        PHopscotchBoard->GetTC(&ptc_action_points);
        if (!ptc_action_points->IsActionPointFree())
            ptc_action_points->SetActionPointAsFree(HopscotchStartIndex);
        const CMessageEvent* message = GetWorld().GetMessageEventManager().FindMostRecentMessage(
            GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_HOPSCOTCH_PLAYING), CMessageEventFilter_IsOriginatedByThing(GetCreature().GetUniqueID())));
        if (!message)
            GetWorld().GetMessageEventManager().RemoveMessage(message);
    }
}
