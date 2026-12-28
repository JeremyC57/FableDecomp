#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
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
#define FABLE_RETAIL_CAIBRAIN_STATEGROUPTEXT
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT
#define FABLE_RETAIL_CAISTATEGROUP_DRUNK_UPDATE_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_DRUNK_CTOR
#define FABLE_RETAIL_VT_CTCDRUNKENNESS
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_Drunk.h"
#include "engine/CTCDrunkenness.h"

bool CAIStateGroup_Drunk::IsRunnable()
{
    if (PeekWorld().GetMessageEventManager().FindMostRecentMessage(
            GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_PLAYER_INTERACTION), CMessageEventFilter_IsTargettedAtThing(GetCreature()))))
        return false;
    const CTCDrunkenness* ptc_drunkenness;
    return !PBrain->PeekCurrentStateGroupName()
        && static_cast<const CThing&>(GetCreature()).PeekTC(&ptc_drunkenness)
        && ptc_drunkenness->IsDrunk();
}
