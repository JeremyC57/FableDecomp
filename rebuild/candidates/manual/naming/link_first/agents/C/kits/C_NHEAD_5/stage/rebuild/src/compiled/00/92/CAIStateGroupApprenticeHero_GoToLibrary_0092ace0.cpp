// CAIStateGroup_ApprenticeHero::GoToLibrary() -- walk to the library marker, face along it and play the peruse-library animation; true when there is no marker or the animation finished
// Leaf: ?GoToLibrary@CAIStateGroup_ApprenticeHero@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0092ACE0, 389 bytes, thiscall, plain `ret`.
// Shape: LookFov is a file-static here: an extern global schedules its `mov edx,[0138CBA8]` before the first look-target fld, the static
//   after it, as retail (0x0092ADD1..0x0092ADDE). LookFov: a static float in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Name: FableWin.pdb ?GoToLibrary@CAIStateGroup_ApprenticeHero@@IAE_NXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ONE_EXPRESSION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_SCRIPTNAME
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_GOTOLIBRARY
#include <math.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_PlayCombatAnimation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_ApprenticeHero.h"

static float LookFov = 0.01f;             // 0x0138CBA8

bool CAIStateGroup_ApprenticeHero::GoToLibrary()
{
    CThingGameObject* library = GetObjectWithScriptName("LibraryMarker");
    if (!library)
        return true;
    C3DVector centre;
    float radius;
    library->GetPhysicsTC()->GetBoundingInfo(centre, radius);
    bool reached;
    if (AIAction_MoveToPos(ACTION_REPEAT_UNTIL_FINISHED, centre, reached, AI_MOVEMENT_WALKING, true, true, 0, true, 0.0f) != AI_ACTION_FINISHED)
        return false;
    else {
        C3DVector direction = library->GetPhysicsTC()->GetRHSet().GetForward();
        direction /= direction.GetMagnitude2D();
        const C3DVector& position = library->GetPos();
        C3DVector target = direction + position;
        if (AIAction_LookAtPos(ACTION_REPEAT_UNTIL_FINISHED, target, 0xb, LookFov) != AI_ACTION_FINISHED)
            return false;
        bool failed = AIAction_PerformActionAndWait(CCreatureAction_PlayCombatAnimation(GetCreature(), "ST_TRAINEE_PERUSE_LIBRARY", true),
            false) != AI_ACTION_FINISHED;
        return failed ? false : true;
    }
}
