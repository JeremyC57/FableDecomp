// CAIStateGroup_MinionKidGroupTag::IsRunnable() -- after seven seconds out of the game: join the nearest kid tag group whose nearest member is within 8, else answer a nearby tag invitation (0x2e) by creating a marker-light group and joining it as the initiator, else post the creature's own invitation unless one is queued
// Leaf: ?IsRunnable@CAIStateGroup_MinionKidGroupTag@@UAE_NXZ
// Flags: /d2inlT107
// Inline-budget: /d2inlT107 -- for the copy of FindMostRecentMessage (home 0x00934E50) this object emits: at the default budget its bytes differ
//   from the home's. This function itself is the same at the default budget and from 107 to 130; 100 to 106 break it (889 or 994 bytes v 853).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00934920, length 853 bytes (+ int3 padding), plain `ret`, frame 0x30.
// Shape: the distance is sqrt(dz*dz + dy*dy + dx*dx) of component locals; InitialTagPos takes the implicit operator=.
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_CMESSAGEEVENT_ORIGINATOR_ORIGINAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_ORIGINAL_LOCAL
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE
#define FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_IN2DRANGE_CTOR
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER_CONST
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_KID_EVADE_PASS23
#define FABLE_RETAIL_CTCCREATUREGROUP_STATGETINTERFACETYPE_INLINE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/EAIAction.h"
#include "engine/EMessageEventType.h"
class CMessageEvent;
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMessageEvent.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CThingSearchTools.h"
#include "engine/CTCDInternalMarker.h"
#include "engine/CAIStateGroup_MinionKidGroupTag.h"
#include "engine/CTCCreatureGroupTag.h"
#include "engine/CThingCompare_NearestGroupByMember.h"
bool CAIStateGroup_MinionKidGroupTag::IsRunnable()
{
    if (CWorld::GetFrame() - FrameLastPlayedIn < CMainGameComponent::GetConstantFPS() * 7)
        return false;
    InitiatedTag = false;
    {
        CThing* group;
        CThingCompare_NearestGroupByMember compare;
        compare.Pos = GetCreature().GetPos();
        if (PeekThingSearchTools().GetPBestThing(CThingFilter_HasTC(TCI_CREATURE_GROUP_TAG), compare, &group)) {
            group->GetTC(&PTCGroupTag);
            const CTCCreatureGroupTag* tag = PTCGroupTag;
            const CThingAICreature* nearest = tag->GetNearestMember(GetCreature().GetPos());
            if (nearest && (nearest->GetPos() - GetCreature().GetPos()).GetMagnitude() < 8.0f && PTCGroupTag->AddNewMember(&GetCreature())) {
                InitialTagPos = GetCreature().PeekPos();
                return true;
            }
        }
    }
    {
        const CMessageEvent* invitation = GetWorld().GetMessageEventManager().FindMostRecentMessage(
            GFFilter_Bind3(CMessageEventFilter_IsOfType(MESSAGE_EVENT_REQUEST_GAME_OF_TAG),
                CMessageEventFilter_ThingSearchFilter<CThingFilter_IsNot>(CThingFilter_IsNot(GetCreature())),
                CMessageEventFilter_ThingSearchFilter<CThingFilter_In2DRange>(CThingFilter_In2DRange(GetCreature().GetPos(), 8.0f))));
        if (invitation) {
            long markerDef = GetWorld().PeekDefinitionManager().GetDefGlobalIndexFromName("INTERNAL_MARKER_LIGHT");
            CThing* marker = CTCDInternalMarker::Create(markerDef, GetCreature().GetPos());
            PTCGroupTag = (CTCCreatureGroupTag*)marker->AddTC("CTCCreatureGroupTag", false, 0);
            if (PTCGroupTag && PTCGroupTag->AddNewMember(&GetCreature())) {
                GetWorld().GetMessageEventManager().RemoveMessage(invitation);
                InitialTagPos = GetCreature().PeekPos();
                InitiatedTag = true;
                return true;
            }
        }
    }
    if (!GetWorld().GetMessageEventManager().FindMostRecentMessage(
            GFFilter_Bind3(CMessageEventFilter_IsOfType(MESSAGE_EVENT_REQUEST_GAME_OF_TAG), CMessageEventFilter_IsOriginatedByThing(GetCreature()),
                CMessageEventFilter_ThingSearchFilter<CThingFilter_In2DRange>(CThingFilter_In2DRange(GetCreature().GetPos(), 8.0f))))) {
        CThingAICreature& creature = GetCreature();
        long fps = CMainGameComponent::GetConstantFPS();
        GetWorld().GetMessageEventManager().AddMessage(MESSAGE_EVENT_REQUEST_GAME_OF_TAG, (unsigned long)(fps * 4.0f), creature.PeekPos(), &creature, 0, 8.0f, 8.0f, 0);
    }
    return false;
}
