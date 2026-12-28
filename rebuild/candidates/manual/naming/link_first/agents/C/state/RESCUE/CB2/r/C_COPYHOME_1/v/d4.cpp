// CAIStateGroup_MinionGossip::OnReplace() -- withdraws the creature's own request for a gossip, clears the gossip partner, ends the gossip mode (0x1B) and notes the frame of the last gossip
// Leaf: ?OnReplace@CAIStateGroup_MinionGossip@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090CA60, length 287 bytes (+ int3 padding).
// Callees: CMessageEventFilter_IsOriginatedByThing ctor 0x006AF2B0, CAIStateGroupBase::GetWorld 0x008FCFC0 (twice),
//   CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<IsOfType, IsOriginatedByThing> > 0x0090DEE0 (the spelling of FableWin.pdb),
//   CMessageEventManager::RemoveMessage 0x00493B5B, CVectorMap::LowerBound 0x0040F020 (GetTC, expanded: CTCGossip is bit 1 of +0x38,
//   CTCCreatureModeManager bit 17 of +0x24), CBaseIntelligentPointer ctor / SetPItem / GetPItem / dtor (temporary, vtable 0x0123E7E0),
//   CTCCreatureModeManager::RemoveMode 0x0073ABA0, CWorld::GetFrame 0x0049D870.
// Shape: both components are used without a test; the gossip partner is cleared through a CIntelligentPointer temporary of null.
// The unused copy of the called template in this object has the bytes of 0x0090DEE0.
#define FABLE_RETAIL_TARGET_GETTC_LOOKUP_PASS33
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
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
#define FABLE_RETAIL_CAISTATEGROUP_GOSSIP
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL
#include "fable_string.h"
#include "engine/EMessageEventType.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCGossip.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionGossip.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"

void CAIStateGroup_MinionGossip::OnReplace()
{
    const CMessageEvent* message = GetWorld().GetMessageEventManager().FindMostRecentMessage(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_REQUEST_GOSSIP), CMessageEventFilter_IsOriginatedByThing(GetCreature())));
    if (message)
        GetWorld().GetMessageEventManager().RemoveMessage(message);
    CTCGossip* ptc_gossip;
    GetCreature().GetTC(&ptc_gossip);
    ptc_gossip->Gossipee = CIntelligentPointer<CThingAICreature>(0);
    CTCCreatureModeManager* ptc_modes;
    GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER,&ptc_modes);
    ptc_modes->RemoveMode(0x1b);
    FrameOfLastGossip = CWorld::GetFrame();
}
