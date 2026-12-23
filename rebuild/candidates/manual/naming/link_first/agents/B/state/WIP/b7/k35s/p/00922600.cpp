// CAIStateGroup_Drunk::IsRunnable() -- runnable when no "drunk" message (type 0x14) aimed at the creature is pending,
// has no scripted override, and its drunk component (interface 0xc3) reports it is drunk.
// Leaf: ?IsRunnable@CAIStateGroup_Drunk@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00922600, length 166 bytes (+ int3 padding). Vtable slot 11.
// Callees: CMessageEventFilter_IsTargettedAtThing ctor @ 0x006AF290, the second world accessor @ 0x008FCFA0
// (message manager at +0x60), CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<IsOfType,
// IsTargettedAtThing>> @ 0x008D46D0, CAIBrain::PeekCurrentStateGroupName @ 0x0088B7D0 (`[+0x38] ? [+0x38]+0xc : 0`; the manifest's
// CEditWorld::DrawGetWorldMap label was propagated), CVectorMap::LowerBound @ 0x004365B0 (interface 0xc3).
// Shape: the filter chain `IsOfType(0x14) && IsTargettedAtThing(creature)` is built in the frame (Bind2 pair of
// pointers at +8/+0xc, the type at +4, the UID filter at +0x10); a hit returns `xor al,al`; the rest is one
// `&&` chain returned through the full register (`mov eax,1` / `xor eax,eax`), the creature reloaded from PBrain.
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
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL  // the IsOriginatedByThing ctor declared only (home 0x006AF2B0)
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL   // the IsTargettedAtThing ctor declared only (home 0x006AF290)
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE  // the member template's body visible, called out of line
#define FABLE_RETAIL_CAISTATEGROUP_DRUNK_UPDATE_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_DRUNK_CTOR
#define FABLE_RETAIL_CAIBRAIN_STATEGROUPTEXT
#define FABLE_RETAIL_GREETING_PASS23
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
#include "engine/CAIStateGroup_Drunk.h"
#include "engine/CTCDrunkenness.h"
bool CAIStateGroup_Drunk::IsRunnable()
{
    if (PeekWorld().GetMessageEventManager().FindMostRecentMessage(
        GFFilter_Bind2(CMessageEventFilter_IsOfType(MESSAGE_EVENT_PLAYER_INTERACTION), CMessageEventFilter_IsTargettedAtThing(GetCreature()))) != 0)
        return false;
    const CTCDrunkenness* ptc_drunkenness;
    return PBrain->PeekCurrentStateGroupName() == 0 && GetCreature().PeekTC(&ptc_drunkenness) && ptc_drunkenness->IsDrunk();
}
