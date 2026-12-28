// CAIStateGroup_GoToPub::GetPaymentRequestReplyMessage() -- wait for the barman's reply message (type 0x30, MESSAGE_EVENT_PAYMENT_REQUEST) aimed
//   at this creature; on arrival remove it and report success
// Leaf: ?GetPaymentRequestReplyMessage@CAIStateGroup_GoToPub@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00947E20, length 132 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PBarman at +0x2c, through operator*), the filter constructors
//   CMessageEventFilter_IsTargettedAtThing(const CThing&) @ 0x006AF290 and CMessageEventFilter_IsOriginatedByThing(const CThing&) @ 0x006AF2B0,
//   CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind3<IsOfType, IsOriginatedByThing, IsTargettedAtThing> > @ 0x0091A670
//   (Ego_r.pdb + FableWin.pdb), CAIStateGroupBase::GetWorld @ 0x008FCFC0, CMessageEventManager::RemoveMessage @ 0x00493B5B.
// Shape: the same body as CAIStateGroup_TavernKeeper::GetPaymentFinishedMessage 0x00968460 without its alive test: GFFilter_Bind3 builds the
//   bound filter in place from the three filters, the callback runs with ACTION_REPEAT_CALLBACK, and on AI_ACTION_FINISHED the event is
//   removed through the world's message manager (+0x60) and `true` returns via `mov al,1`.
// B3 (group 2, binder of 0x0091A670): was a local model whose same-TU stand-in ?AIAction_WaitForMessage@CAIStateGroupBase@@QAEJJ...@Z called
//   a sink. Now on the shared headers with the TavernKeeper rows' opt-ins: the callback body is the one header body
//   (FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE_BODY) and FindMostRecentMessage is visible but out of line (FINDRECENT_OUTOFLINE), so this
//   TU's pick-any copies of 0x0091A670 / 0x0091A5B0 are the retail bytes, identical to the rows'. The filters' operator() are declared only
//   (the PASS29 opt-ins), as retail calls them out of line from 0x0091A5B0.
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
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL  // the IsOriginatedByThing ctor declared only (strong home 0x006AF2B0)
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_PAYMENTREPLY
#include "engine/EAIAction.h"
#include "engine/EMessageEventType.h"
class CMessageEvent;
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_GoToPub.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind3.h"
// AIAction_WaitForMessageCallback (0x0091A670) and FindMostRecentMessage (0x0091A5B0): the header bodies, pick-any copies identical to the rows'.
bool CAIStateGroup_GoToPub::GetPaymentRequestReplyMessage()
{
 const CMessageEvent* pevent;
 if(AIAction_WaitForMessageCallback(ACTION_REPEAT_CALLBACK,
   GFFilter_Bind3(CMessageEventFilter_IsOfType(MESSAGE_EVENT_PAYMENT_REQUEST),
     CMessageEventFilter_IsOriginatedByThing(*PBarman),CMessageEventFilter_IsTargettedAtThing(GetCreature())),&pevent)==AI_ACTION_FINISHED){
  GetWorld().GetMessageEventManager().RemoveMessage(pevent);
  return false;
 }
 return false;
}
