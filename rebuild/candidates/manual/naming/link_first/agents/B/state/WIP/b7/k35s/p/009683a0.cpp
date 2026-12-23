// CAIStateGroup_TavernKeeper::GetPaymentRequest() -- wait for a "payment request" message (type 0x30) aimed at
// this creature; on success adopt its creature originator as PPayee and its extra data as JugSlot.
// Leaf: ?GetPaymentRequest@CAIStateGroup_TavernKeeper@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009683A0, length 192 bytes (+ int3 padding).
// Callees: CMessageEventFilter_IsTargettedAtThing ctor @ 0x006AF290, the state group's message wait
// AIAction_WaitForMessageCallback<CFilter_Bind2<IsOfType, IsTargettedAtThing>>(mode 2, filter, &PaymentRequestMessage) @ 0x00969760
// (returns 2 on a hit; the manifest's "CCOE_AltarEvil::Main" label is propagated), CBaseIntelligentPointer
// GetPItem @ 0x00A01B50 / ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10, CIntelligentPointer
// <CThingAICreature> vtable 0x0123E7E0.
// Shape: the filter chain `IsOfType(0x30) && IsTargettedAtThing(creature)` passed by const reference (frame: type,
// unused slot, Bind2 pair, 8-byte UID); the event's typed originator is an inline accessor (null unless the
// thing's +0x6c low five bits are all set) assigned through a converting temporary.
// Model: the shared engine headers with their opt-ins.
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
#define FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29            // filters IsOfType / IsOriginatedByThing: operator() declared only (0x006AF1C0 / 0x006AF200)
#define FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29     // filter IsTargettedAtThing: operator() declared only (0x006AF1E0)
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_GETPAYMENTREQUEST
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CMESSAGEEVENT_ORIGINATOR_ORIGINAL
#include "engine/EAIAction.h"
#include "engine/EMessageEventType.h"
class CMessageEvent;
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_TavernKeeper.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CFilter_Bind3.h"
#include "engine/ThingAlive.h"
bool CAIStateGroup_TavernKeeper::GetPaymentRequest()                   // 0x009683A0
{
 if(AIAction_WaitForMessageCallback(ACTION_REPEAT_CALLBACK,
   GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_PAYMENT_REQUEST),CMessageEventFilter_IsTargettedAtThing(GetCreature())),
   &PaymentRequestMessage)==AI_ACTION_FINISHED){
  PPayee=PaymentRequestMessage->GetPOriginator<CThingAICreature>();
  JugSlot=PaymentRequestMessage->ExtraData;
  return true;
 }
 return false;
}
