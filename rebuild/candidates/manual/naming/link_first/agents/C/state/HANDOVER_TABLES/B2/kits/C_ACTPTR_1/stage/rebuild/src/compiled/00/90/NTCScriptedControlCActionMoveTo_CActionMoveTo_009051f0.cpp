// Leaf: ??0CActionMoveTo@NTCScriptedControl@@QAE@AAVCThing@@W4EMovementType@@M_N22222@Z
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CACTIONMOVETO_ONACTIVATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
inline CScriptThing::CScriptThing() : CBaseClass() { }
inline CScriptThing::~CScriptThing() { }

namespace NTCScriptedControl {

CActionMoveTo::CActionMoveTo(CThing& target, EMovementType movementType, float proximity, bool faceMovement,
                             bool avoidDynamicObstacles, bool useActionPoint, bool useBackupProximity,
                             bool cancelAllActionsOnFailure, bool ignorePathPreferability)
    : CTCScriptedControl::CActionBase()
    , MovementType(movementType)
    , FaceMovement(faceMovement)
    , Proximity(proximity)
    , PTargetThing(target.GetScriptThing())
    , UseTargetThing(true)
    , PTCOldPhysics(0)
    , PRouteThing()
    , UseRouteThing(false)
    , AvoidDynamicObstacles(avoidDynamicObstacles)
    , PreviousPushableByHero(false)
    , UseActionPoint(useActionPoint)
    , ActionPointIndex(-1)
    , GotActionPointIndex(false)
    , UseBackupProximityForActionPointIfRouteBlocked(useBackupProximity)
    , CancelAllActionsOnFailure(cancelAllActionsOnFailure)
    , IgnorePathPreferability(ignorePathPreferability)
{
}

}
