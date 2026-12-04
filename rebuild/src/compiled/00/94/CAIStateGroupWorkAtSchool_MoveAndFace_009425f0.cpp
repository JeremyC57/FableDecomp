// Leaf: ?MoveAndFace@CAIStateGroup_WorkAtSchool@@IAE_NVC3DVector@@M0@Z
// FableWin ai_state_group_work_at_school.obj records go_to, proximity, look_at, movement, ret and nav_route_calculated.
#include "engine/fable_ai_action_enums.h"
#define FABLE_RETAIL_WORKATSCHOOL_MOVE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

#include "engine/CAIStateGroup_WorkAtSchool.h"

bool CAIStateGroup_WorkAtSchool::MoveAndFace(C3DVector go_to, float proximity, C3DVector look_at)
{
    EMovementType movement = (go_to - GetCreature().GetPos()).GetMagnitude() < 10.0f ? AI_MOVEMENT_WALKING : AI_MOVEMENT_RUNNING;
    EAIActionReturn ret;
    do {
        bool nav_route_calculated;
        ret = AIAction_MoveToPosProximity(ACTION_REPEAT_CALLBACK, go_to, proximity, nav_route_calculated, movement, true, false, true, 0, true, 0.0f);
    } while (ret == AI_ACTION_IN_PROGRESS);
    if (ret != AI_ACTION_FINISHED)
        return false;
    do {
        ret = AIAction_LookAtPos(ACTION_REPEAT_CALLBACK, look_at, 0x11, 0.0027777f);
    } while (ret == AI_ACTION_IN_PROGRESS);
    return ret == AI_ACTION_FINISHED ? true : false;
}