// Leaf: ?Update@CAIStateGroup_MinionWander@@UAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_SUBDEF_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CAISTATEGROUPBASE_MINIONIDLE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MINIONWANDER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONWANDER
#define FABLE_RETAIL_CTCAISCRATCHPAD_GETWANDERCENTREPOINT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureNavigationDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/C3DVector.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionWander.h"

void CAIStateGroup_MinionWander::Update()
{
    CTCAIScratchpad* scratchpad;
    GetCreature().GetTC(&scratchpad);
    CDefPointer<const CCreatureNavigationDef> navigation_def;
    GetCreature().PeekBaseDef().GetSubDef(&navigation_def);
    C3DVector start = GetCreature().GetPos();
    bool reached;
    do {
        if (AIAction_MinionWander(AI_MOVEMENT_WALKING, 0) != 2)
            return;
        if (AIAction_MinionIdle() != 2)
            return;
        C3DVector centre = scratchpad->ScriptingStateGroup == ESSG_WANDER_NEAR ? scratchpad->GetWanderCentrePoint() : start;
        float radius = scratchpad->ScriptingStateGroup == ESSG_WANDER_NEAR ? scratchpad->WanderMaxDistance : 10.0f;
        float distance_squared;
        {
            const C3DVector& pos = GetCreature().GetPos();
            float dx = pos.X - centre.X;
            float dy = pos.Y - centre.Y;
            distance_squared = dy * dy + dx * dx;
        }
        float radius_squared = radius * radius;
        if (!(distance_squared < radius_squared)) {
            reached = false;
            if (AIAction_MoveToPosProximity(ACTION_REPEAT_UNTIL_FINISHED, centre, radius, reached, AI_MOVEMENT_WALKING, true, false, navigation_def->AvoidDynamicObstacles, 0, true, 0.0f) != 2) {
                Terminate();
                return;
            }
            if (AIAction_MinionIdle() != 2) {
                Terminate();
                return;
            }
        }
    } while (AIAction_DoNothing() == 4);
}
