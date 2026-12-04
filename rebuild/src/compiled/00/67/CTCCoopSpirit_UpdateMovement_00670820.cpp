// Leaf: ?UpdateMovement@CTCCoopSpirit@@AAEXXZ
#define FABLE_RETAIL_CTCCOOPSPIRIT_MOVEMENT
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_ACCUMULATE_XYZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCPHYSICSBASE_MOVE_ACCESSORS
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTCPHYSICSBASE_SETASMOVING
#include "rebuild_abi.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCoopSpirit.h"
#include "engine/GFAngles.h"

void CTCCoopSpirit::UpdateMovement()
{
    CTCPhysicsBase* tc_physics = GetParentThing().GetPhysicsTC();
    C3DVector velocity = tc_physics->GetVelocity();
    float vel_mag = velocity.GetMagnitude();
    if (vel_mag > DELTA_NOTIONAL_ZERO) {
        velocity.Normalise();
        if (vel_mag > GetMaxVelocity())
            vel_mag = GetMaxVelocity();
        velocity *= vel_mag;
        tc_physics->SetVelocity(velocity);
        tc_physics->SetFacingAngleXY(velocity.GetAngleXY());
    }
    UpdateAppliedMovement();
    UpdateAttractionToMaster();
    UpdateScreenRestrictingForces();
    if (static_cast<CThingCreatureBase&>(GetParentThing()).IsPerformingAnyAction())
        NoMovementTimer = 0;
    else
        ++NoMovementTimer;
}