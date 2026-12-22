// CAIStateGroup_MinionKidCalledToMother::FindCallHomeEvent() -- the most recent "call home" message (type 1) that
// Leaf: ?FindCallHomeEvent@CAIStateGroup_MinionKidCalledToMother@@AAEPBVCMessageEvent@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090EE20, length 134 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (twice, on the creature's PMother at +0x180),
// CMessageEventFilter_IsOriginatedByThing::ctor(const CThing*) @ 0x006AF2B0 (out of line, copies the 64-bit
// UID), the second world accessor @ 0x008FCFA0 (message manager at +0x60), CMessageEventManager::
// FindMostRecentMessage<CFilter_Bind3<IsOfType, IsOriginatedByThing, IsForThing>> @ 0x0090EDC0.
// Shape: the mother is a local tested for null and for the dead bit (+0x91 bit 0; retail keeps the constant 1
// in ecx and reuses it as the type-1 store); then the filter chain `IsOfType(1) && IsOriginatedByThing(mother)
// && IsForThing(creature)` by const reference: 0x1c-byte frame with the type at +4, the creature at +8, the
// 8-byte UID filter at +0xc and the Bind3 pointers at +0x14..+0x1c; `xor eax,eax` null result.
// Model: the shared engine headers with their opt-ins; no local model.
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
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL  // the IsOriginatedByThing ctor declared only (strong home 0x006AF2B0)
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL   // the IsTargettedAtThing ctor declared only (strong home 0x006AF290)
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE  // the member template's body visible, called out of line
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDCALLEDTOMOTHER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDCALLEDTOMOTHER_FINDCALLHOMEEVENT
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_GETMOTHERCREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_CMESSAGEEVENTFILTER_CANBEHEARD_CTOR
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
#include "engine/CFilter_Bind3.h"
#include "engine/CMessageEventFilter_CanBeHeard.h"
#include "engine/CAIStateGroup_MinionKidCalledToMother.h"
const CMessageEvent* CAIStateGroup_MinionKidCalledToMother::FindCallHomeEvent()
{
    CThingAICreature* mother = GetCreature().GetMotherCreature();
    if (mother != 0 && !mother->IsDead()) {
        return PeekWorld().GetMessageEventManager().FindMostRecentMessage(
            GFFilter_Bind3(CMessageEventFilter_IsOfType(MESSAGE_EVENT_CALL_CHILDREN_HOME),
                CMessageEventFilter_IsOriginatedByThing(*GetCreature().GetMotherCreature()),
                CMessageEventFilter_CanBeHeard(GetCreature())));
    }
    return 0;
}
