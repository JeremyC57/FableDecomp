// CAIStateGroup_Drunk::IsRunnable() -- the group can start when no player interaction is aimed at the creature, its brain runs no state group, and it is drunk
// Leaf: ?IsRunnable@CAIStateGroup_Drunk@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00922600, length 166 bytes (+ int3 padding), slot 11 of the class table. FableWin.pdb: ai_state_group_drunk.cpp, lines 70-82.
// Callees: CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&) 0x006AF290, CAIStateGroupBase::PeekWorld 0x008FCFA0,
//   CMessageEventManager::FindMostRecentMessage with the bound pair of filters 0x008D46D0, CAIBrain::PeekCurrentStateGroupName 0x0088B7D0, the const LowerBound 0x004365B0
//   of the component map (interface 0xC3, drunkenness).
// Shape: a message gives `xor al,al`; the three other tests are one && chain that is returned through eax.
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
        && (static_cast<const CThing&>(GetCreature()).PeekTC(&ptc_drunkenness), true)
        && ptc_drunkenness->IsDrunk();
}
