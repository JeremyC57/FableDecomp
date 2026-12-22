// Leaf: ?Update@CAIStateGroup_LookAtInterestingThings@@MAEXXZ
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
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_FIND_INTERESTING
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureNavigationDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/C3DVector.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_LookAtInterestingThings.h"

void CAIStateGroup_LookAtInterestingThings::Update()
{
    CIntelligentPointer<CThing> thing(FindInterestingThing());
    if (!IS_THING_ALIVE(thing))
        return;
    CDefPointer<const CCreatureNavigationDef> navigation_def;
    GetCreature().PeekBaseDef().GetSubDef(&navigation_def);
    bool arrived;
    for (;;) {
        if (thing.GetPItem() == 0) {
            Terminate();
            return;
        }
        long result = AIAction_MoveToPosProximity(ACTION_REPEAT_CALLBACK, thing->GetPos(), 6.0f, arrived, AI_MOVEMENT_WALKING, true, false,
                                                  navigation_def->AvoidDynamicObstacles, 0, true, 0.0f);
        if (result == 4)
            continue;
        if (result == 2) {
            for (;;) {
                if (thing.GetPItem() == 0) {
                    Terminate();
                    return;
                }
                if (AIAction_LookAtPos((EAIActionRepeat)2, thing->GetPos(), 0x11, 0.0027777f) == 4)
                    continue;
                break;
            }
        } else if (result == 3)
            thing->RemoveTC((ETCInterfaceType)0xb3);
        Terminate();
        return;
    }
}
