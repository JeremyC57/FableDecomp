// Leaf: ?GetViewPosInFocalPlane@CScriptModuleBase@NCameraModes@@IBE?AVC3DVector@@ABV3@0@Z
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR_NONZERO_SQUARED_XYZ
#define FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULESPLINE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#define FABLE_RETAIL_PROJECTILE_SETFOV_PASS28
#include "engine/CThing.h"
#include "engine/NCameraModes_CScriptModuleBase.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/CTCCameraPointScriptedSpline.h"
#include "engine/ThingAlive.h"
#include <math.h>
#pragma intrinsic(fabs)
namespace NCameraModes {
C3DVector CScriptModuleBase::GetViewPosInFocalPlane(const C3DVector& pos, const C3DVector& dir) const
{
    C3DVector result = pos + dir;
    if (IS_THING_ALIVE(PThingOrigin)) {
        C3DVector origin = CoordOrigin;
        C3DVector forward = CoordAxis.GetForward();
        C3DVector up = CoordAxis.GetUp();
        // FableWin Cross delegates to operator^. The retail focal plane expands the operator.
        C3DVector normal = forward ^ up;
        if (normal.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO) {
            normal.AccurateNormalise();
            float denominator = normal.Dot(dir);
            if (fabs(denominator) > DELTA_NOTIONAL_ZERO) {
                float t = (origin - pos).Dot(normal) / denominator;
                if (t > 1.0f - DELTA_NOTIONAL_ZERO)
                    result = pos + dir * t;
            }
        }
    }
    return result;
}

void CScriptModuleSpline::Update()
{
    CTCCameraPointScriptedSpline* ptc_spline;
    if (IS_THING_ALIVE(GetPCameraPoint()) && GetPCameraPoint()->GetTC(&ptc_spline)) {
        if (!FinishedSpline) {
            C3DVector pos;
            C3DVector look_direction;
            float fov;
            float roll;
            const C3DVector* base = &GetCoordOrigin();
            const CRightHandedSet* rhs = &GetCoordAxis();
            Index = ptc_spline->UpdateCameraParams(Index, pos, look_direction, fov, roll, FinishedSpline, base, rhs);
            CurrentSplineFOV = fov;
            CurrentSplineRollAngle = roll;
            if (FinishedSpline && ptc_spline->IsSelfTerminate())
                ReallyFinished = true;
            if (look_direction.IsNonZero())
                look_direction.AccurateNormalise();
            C3DVector view_pos = GetViewPosInFocalPlane(pos, look_direction);
            GetOwner().SetPosition(pos);
            GetOwner().SetObservedPos(view_pos);
            GetOwner().SetFOV(fov);
            GetOwner().SetRollAngle(roll);
        }
    } else {
        FinishedSpline = true;
        ReallyFinished = true;
    }
}
}
