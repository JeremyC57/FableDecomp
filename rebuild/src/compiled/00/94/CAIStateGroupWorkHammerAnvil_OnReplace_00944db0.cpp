// CAIStateGroup_WorkHammerAnvil::OnReplace() -- give back the anvil's action point (when it was taken and the anvil
// is alive), stop the creature's current action, drop whatever is in both carry slots and make it pushable again.
// Leaf: ?OnReplace@CAIStateGroup_WorkHammerAnvil@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00944DB0, length 206 bytes (+ int3 padding).
// Data: "CARRY_SLOT_RIGHT_HAND" 0x01265440, "CARRY_SLOT_LEFT_HAND" 0x01265428.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29
#define FABLE_RETAIL_CAISTATEGROUPBASE_SETPUSHABLEBYHERO
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_CLASS
#define FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_OVERRIDES
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_WorkHammerAnvil.h"
#include "engine/ThingAlive.h"

void CAIStateGroup_WorkHammerAnvil::OnReplace()
{
    if (IS_THING_ALIVE(PAnvil) && TookActionPoint) {
        CTCSingleUserActionPoints* ptc_action_points;
        if (PAnvil.Get()->GetTC(&ptc_action_points))
            ptc_action_points->SetActionPointAsFree(ActionPointIndex);
    }
    GetCreature().FinishCurrentAction();
    DestroyItem("CARRY_SLOT_RIGHT_HAND");
    DestroyItem("CARRY_SLOT_LEFT_HAND");
    SetPushableByHero(true);
}
