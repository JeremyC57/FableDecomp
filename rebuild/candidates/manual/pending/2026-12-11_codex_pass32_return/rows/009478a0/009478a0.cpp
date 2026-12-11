// Leaf: ?IsRunnable@CAIStateGroup_StayNearFoodHall@@UAE_NXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE_OUTOFLINE
#define FABLE_RETAIL_FOOD_HALL_GATHER
#define FABLE_RETAIL_CTCVILLAGE_TAVERN
#include "fable_string.h"
#include "engine/ESimBuildingProperty.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroup_StayNearFoodHall.h"
#include "engine/CAIBrain.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/GFWorldDistance.h"

namespace {
const float DISTANCE_FROM_FOOD_HALL_TO_KEEP_WITHIN = 15.0f;
}

bool CAIStateGroup_StayNearFoodHall::IsRunnable()
{
    bool is_runnable = false;
    PFoodHall = 0;
    CTCVillageMember* ptc_village_member;
    if (GetCreature().GetTC(&ptc_village_member)) {
        CTCVillage* ptc_village = ptc_village_member->GetPVillage();
        if (ptc_village && IsMealTime()) {
            PFoodHall = ptc_village->GetNearestBuildingWithProperty(
                GetCreature().GetPos(), SIM_BUILDING_PROPERTY_FOOD_HALL);
            if (PFoodHall != 0) {
                GatherPos = GetCreature().GetGatherPosInBuilding(PFoodHall);
                is_runnable = !GFWorld2DDistanceSmallerThan(
                    GetCreature().GetPos(), GatherPos, DISTANCE_FROM_FOOD_HALL_TO_KEEP_WITHIN, false);
            } else {
                is_runnable = false;
            }
        }
    }
    return is_runnable;
}
