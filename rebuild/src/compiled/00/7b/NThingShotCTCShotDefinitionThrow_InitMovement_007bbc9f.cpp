// Leaf: ?InitMovement@CTCShotDefinitionThrow@NThingShot@@MAEXXZ
#include <math.h>

#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#pragma intrinsic(sqrt, sin, cos)
#endif
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ONE_EXPRESSION
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_LOCALS
#define FABLE_RETAIL_C3DVECTOR_SCALE_X_PAREN
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_APPLYACCELERATION
#define FABLE_RETAIL_CTCPHYSICSBASE_SETVELOCITY_OUTOFLINE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#include "rebuild_abi.h"
#include "engine/GFSqr.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"

namespace NThingShot {

void CTCShotDefinitionThrow::InitMovement()
{
    C3DVector fire_at_pos = GetShootAtPos();
    C3DVector line_to_target = fire_at_pos - GetParentThing().GetPos();
    float offset_height = line_to_target.Z;
    line_to_target.Z = 0.0f;
    float dist_xy = line_to_target.GetMagnitude2D();
    line_to_target /= dist_xy;

    const float theta = 0.125f;
    const float grav_mag = 0.12f;
    float one_on_v_sqr = static_cast<float>(
        (((dist_xy / GFSin(theta)) * GFCos(theta)) - offset_height)
        * (2.0f * GFSqr(GFSin(theta))) / ((dist_xy * dist_xy) * grav_mag));

    CTCPhysicsBase* ptc_phys = GetParentThing().GetPhysicsTC();
    ptc_phys->EnableGravity(true);
    if (one_on_v_sqr > DELTA_NOTIONAL_ZERO) {
        float vel = 1.0f / static_cast<float>(sqrt(one_on_v_sqr));
        ptc_phys->SetVelocity((line_to_target * static_cast<float>(GFSin(theta))
            + C3DVector(0.0f, 0.0f, 1.0f) * static_cast<float>(GFCos(theta))) * vel);
    }
}

} // namespace NThingShot