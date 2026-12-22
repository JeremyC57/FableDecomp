// CAIStateGroup_TellStory::Update() -- find the nearest story place marker, then while the villager's village says it is cook time: gather the other creatures within 10 units of the marker, walk to the marker facing a random listener (or the marker's facing point), and tell the story (talk for 2-4 seconds, then act for 3-6); terminates when stopped or cook time ends
// Leaf: ?Update@CAIStateGroup_TellStory@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00942EE0, length 767 bytes (0x68 frame, virtual slot 12).
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_SCHOOLSTORYTIME
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_STANDANDTALK
#include "engine/C3DVector.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroup_TellStory.h"
#include "engine/CAIBrain.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasDefGlobalIndex.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/GFRandom.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/CThingFilter_IsHuman.h"
#include "engine/CFilter_Bind3.h"
void CAIStateGroup_TellStory::Update()
{
    long def_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("STORY_PLACE_MARKER");
    CThing* story_place;
    PeekThingSearchTools().GetPBestThing(CThingFilter_HasDefGlobalIndex(def_index), CThingCompare_Nearest(GetCreature().GetPos()), &story_place);
    C3DVector story_pos = story_place->GetPhysicsTC()->GetPosition();
    C3DVector story_facing = story_place->GetPhysicsTC()->GetFacingVector();
    const CTCVillageMember* ptc_village_member;
    GetCreature().PeekTC(&ptc_village_member);
    while (ptc_village_member->GetPVillage()->IsStoryTime() && !IsStopping()) {
        std::vector<CThingCreatureBase*> listeners;
        PeekThingSearchTools().GetAllThings<CThingCreatureBase>(
            GFFilter_Bind3(CThingFilter_IsHuman(), CThingFilter_IsNot(GetCreature()), CThingFilter_In2DRange(story_pos, 10.0f)), listeners);
        C3DVector look_at;
        if (listeners.size() != 0)
            look_at = listeners[GFRandom(listeners.size(), GetPWorldSeed())]->GetPos();
        else
            look_at = story_facing + story_pos;
        MoveAndFace(story_pos, 0.0f, look_at);
        if (!listeners.empty()) {
            StandAndTalk((float)(GFRandom(3, GetPWorldSeed()) + 2));
            StandAndAct((float)GFRandom(4, GetPWorldSeed()) + 3.0f);
        }
    }
    Terminate();
}
