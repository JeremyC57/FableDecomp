// Leaf: ?Update@CAIStateGroup_StayNearFoodHall@@UAEXXZ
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
#define FABLE_RETAIL_COOKING_POT_MEAL_PASS29
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#include "engine/fable_ai_action_enums.h"
#include "fable_string.h"
#include "engine/ESimBuildingProperty.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroup_StayNearFoodHall.h"
#include "engine/CAIBrain.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/GFWorldDistance.h"

#include "engine/ThingAlive.h"

inline bool CAIStateGroup_StayNearFoodHall::IsMealTime() const
{
    const CTCVillageMember* ptc_village_member;
    if (GetCreature().PeekTC(&ptc_village_member)) {
        CTCVillage* ptc_village = ptc_village_member->GetPVillage();
        if (ptc_village && ptc_village->IsEatTime())
            return true;
    }
    return false;
}

namespace {
const float DISTANCE_FROM_FOOD_HALL_TO_GET_WITHIN = 4.0f;
}

void CAIStateGroup_StayNearFoodHall::Update()
{
    if (!(IS_THING_ALIVE(PFoodHall) && IsMealTime())) {
        Terminate();
        return;
    }
    EAIActionReturn result = AI_ACTION_IN_PROGRESS;
    bool reached;
    do {
        result = AIAction_MoveToPosProximity(ACTION_REPEAT_CALLBACK, GatherPos,
            DISTANCE_FROM_FOOD_HALL_TO_GET_WITHIN, reached, AI_MOVEMENT_WALKING, true, false, true, 0, true, 0.0f);
        if (!(IS_THING_ALIVE(PFoodHall) && IsMealTime())) {
            Terminate();
            return;
        }
    } while (result == AI_ACTION_IN_PROGRESS);
    Terminate();
}
