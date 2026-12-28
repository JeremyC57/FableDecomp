// CAIStateGroup_TavernKeeper::GetPaymentCancelledMessage -- find a cancelled-payment message matching the customer.
// Retail: 0x00968510, 172 bytes; thiscall.
// Grade: VERIFIED_MATCH; see ROW.json and PROBES.md for verification or remaining residue.
// Leaf: ?GetPaymentCancelledMessage@CAIStateGroup_TavernKeeper@@QAE_NXZ
// Flags: none
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE
#define FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE_BODY
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER_CONST
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL   // the constructor that takes the thing is only declared here: 0x006AF290
#define FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29            // filters IsOfType / IsOriginatedByThing: operator() declared only (0x006AF1C0 / 0x006AF200)
#define FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29     // filter IsTargettedAtThing: operator() declared only (0x006AF1E0)
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/EAIAction.h"
#include "engine/EMessageEventType.h"
class CMessageEvent;
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_TavernKeeper.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind3.h"
#include "engine/ThingAlive.h"
// AIAction_WaitForMessageCallback<CFilter_Bind3<...> > (0x0091A670): the shared header body (WAITMESSAGE_BODY), one pick-any copy identical
// to its row's. Its callee FindMostRecentMessage<same filter> (0x0091A5B0) is visible but out of line (FINDRECENT_OUTOFLINE, as the retail
// header's template body under /Ob1) and calls the three filters out of line, as retail does: this TU's copies of both COMDATs are the
// retail bytes, and the leaf keeps its registers (VC7.1 follows the same-TU callee bodies; with the callee declared only it swaps edi/ebx).
bool CAIStateGroup_TavernKeeper::GetPaymentCancelledMessage()
{
 const CMessageEvent* pevent=0;
 if(IS_THING_ALIVE(PPayee)){
  if(AIAction_WaitForMessageCallback(ACTION_REPEAT_CALLBACK,
    GFFilter_Bind3(CMessageEventFilter_IsOfType(MESSAGE_EVENT_PAYMENT_CANCELLED),
      CMessageEventFilter_IsOriginatedByThing(*PPayee),CMessageEventFilter_IsTargettedAtThing(GetCreature())),&pevent)==AI_ACTION_FINISHED){
   GetWorld().GetMessageEventManager().RemoveMessage(pevent);
   return true;
  }
 }
 return false;
}