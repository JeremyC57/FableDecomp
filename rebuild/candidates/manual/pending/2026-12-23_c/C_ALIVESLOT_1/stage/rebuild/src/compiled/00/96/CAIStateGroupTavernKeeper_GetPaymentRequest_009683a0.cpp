// CAIStateGroup_TavernKeeper::GetPaymentRequest() -- look once for a payment request aimed at the tavern keeper; when there is one, remember who asks (PPayee) and which jug slot is meant
// Leaf: ?GetPaymentRequest@CAIStateGroup_TavernKeeper@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009683A0, length 192 bytes (+ int3 padding). FableWin.pdb: ai_state_group_tavern_keeper.cpp, lines 432-446.
// Callees: CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&) 0x006AF290, CAIStateGroupBase::AIAction_WaitForMessageCallback with the
//   bound pair of filters 0x00969760, CBaseIntelligentPointer: GetPItem 0x00A01B50, constructor 0x00A01B10, SetPItem 0x00A01B90, destructor 0x00A01C10.
// Data: class table of CIntelligentPointer<CThingAICreature> 0x0123E7E0.
// Layout: PPayee +0x2C, JugSlot +0x5C, PaymentRequestMessage +0x64.
// Shape: the sender counts only when it is an AI creature (all five low bits of its type flags +0x6C are set); PPayee is written through a temporary pointer.
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32   // the scalar deleting destructor of CIntelligentPointer<CThingAICreature>, 0x004D6931, is built for size
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENT_ORIGINATOR_ORIGINAL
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
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE
#define FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE_BODY
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_GETPAYMENTREQUEST
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE
#include "engine/EAIAction.h"
class CMessageEvent;
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_TavernKeeper.h"

bool CAIStateGroup_TavernKeeper::GetPaymentRequest()
{
    if (AIAction_WaitForMessageCallback(ACTION_REPEAT_CALLBACK,
            GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_PAYMENT_REQUEST), CMessageEventFilter_IsTargettedAtThing(GetCreature())),
            &PaymentRequestMessage) == AI_ACTION_FINISHED) {
        PPayee = PaymentRequestMessage->GetPOriginator<CThingAICreature>();
        JugSlot = PaymentRequestMessage->ExtraData;
        return true;
    }
    return false;
}
