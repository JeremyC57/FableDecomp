// CAIStateGroupBase::AIAction_WaitForMessage(EMessageEventType, CThingCreatureBase*, long) -- yield until stop, a matching event, or strict timeout; retail 0x0097d360, 293 bytes. Callees: IsStopping 0x008fd010, GetPWorld 0x008fcfa0, CWorld::GetFrame 0x0049d870 (static; reads global 0x013b89bc), Yield through CAIBrain slot 2, originator filter constructor 0x006af290, type predicate 0x006af1c0, FindMostRecentMessage 0x008d46d0.
// Leaf: ?AIAction_WaitForMessage@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EMessageEventType@@PBVCThingCreatureBase@@J@Z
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
#define FABLE_RETAIL_CAISTATEGROUPBASE_WAITFORMESSAGE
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
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL  // the IsOriginatedByThing ctor declared only (home 0x006AF2B0)
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL   // the IsTargettedAtThing ctor declared only (home 0x006AF290)
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE  // the member template's body visible, called out of line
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
EAIActionReturn CAIStateGroupBase::AIAction_WaitForMessage(EMessageEventType type, const CThingCreatureBase* originator, long timeout)
{
    if (IsStopping())
        return AI_ACTION_TERMINATE_PROCESS;
    PeekWorld();
    long deadline = CWorld::GetFrame() + timeout;
    while ((PeekWorld(), CWorld::GetFrame()) <= deadline) {
        PBrain->SuspendSuspendableProcess();
        if (IsStopping())
            return AI_ACTION_TERMINATE_PROCESS;
        if (originator) {
            if (PeekWorld().GetMessageEventManager().FindMostRecentMessage(
                    GFFilter_Bind2(CMessageEventFilter_IsOfType(type), CMessageEventFilter_IsTargettedAtThing(*originator))))
                return AI_ACTION_FINISHED;
        } else {
            if (PeekWorld().GetMessageEventManager().FindMostRecentMessage(CMessageEventFilter_IsOfType(type)))
                return AI_ACTION_FINISHED;
        }
    }
    return AI_ACTION_FAILED;
}
