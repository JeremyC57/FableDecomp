// Leaf: ?IsRunnable@CAIStateGroup_TellStory@@MAE_NXZ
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
inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }
bool CAIStateGroup_TellStory::IsRunnable()
{
    CThingBuilding* pwork_building = GetCreature().GetWorkBuilding();
    const CTCVillageMember* ptc_village_member;
    if (pwork_building && GetCreature().PeekTC(&ptc_village_member) && ptc_village_member->GetPVillage()) {
        CDefPointer<const CSimBuildingDef> sim_building_def = pwork_building->PeekPSimDefinition();
        if (sim_building_def.Get()) {
            CTCVillageMember* ptc_building_member;
            if ((sim_building_def->Property & 4) && pwork_building->GetTC(&ptc_building_member) &&
                ptc_building_member->GetPVillage() && ptc_building_member->GetPVillage()->IsStoryTime()) {
                long def_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("STORY_PLACE_MARKER");
                CThing* marker;
                if (PeekThingSearchTools().GetPBestThing(CThingFilter_HasDefGlobalIndex(def_index), CThingCompare_Nearest(GetCreature().GetPos()), &marker))
                    return true;
            }
        }
    }
    return false;
}
