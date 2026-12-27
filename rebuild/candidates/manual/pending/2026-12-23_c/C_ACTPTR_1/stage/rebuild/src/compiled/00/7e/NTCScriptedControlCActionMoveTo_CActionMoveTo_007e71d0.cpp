// Leaf: ??0CActionMoveTo@NTCScriptedControl@@QAE@ABVC3DVector@@W4EMovementType@@M_N2@Z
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
CActionMoveTo::CActionMoveTo(const C3DVector& pos, EMovementType movementType, float proximity, bool faceMovement,
                             bool avoidDynamicObstacles)
    : CTCScriptedControl::CActionBase()
    , Pos(pos)
    , MovementType(movementType)
    , FaceMovement(faceMovement)
    , Proximity(proximity)
    , PTargetThing()
    , UseTargetThing(false)
    , PTCOldPhysics(0)
    , PRouteThing()
    , UseRouteThing(false)
    , AvoidDynamicObstacles(avoidDynamicObstacles)
    , PreviousPushableByHero(false)
    , UseActionPoint(false)
    , ActionPointIndex(-1)
    , GotActionPointIndex(false)
    , UseBackupProximityForActionPointIfRouteBlocked(false)
    , CancelAllActionsOnFailure(false)
    , IgnorePathPreferability(false)
{
}
}
