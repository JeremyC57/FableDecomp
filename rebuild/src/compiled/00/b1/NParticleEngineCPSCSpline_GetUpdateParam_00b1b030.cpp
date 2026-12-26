// NParticleEngine::CPSCSpline::GetUpdateParam(C3DVector& dest, unsigned long, float interp, bool, const CParticleUpdateParameters<unsigned long, unsigned long>& params, unsigned long) -- the spline-follow component: start the update if needed, step along the spline and read the point there
// Leaf: ?GetUpdateParam@CPSCSpline@NParticleEngine@@UAE_NAAVC3DVector@@KM_NABV?$CParticleUpdateParameters@KK@2@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B1B030, length 130 bytes (padded to 144).
// Identity: slot 1 of the class table 0x012A0934, which RTTI gives to NParticleEngine::CPSCSpline (`ret 18h`, six stack arguments; the second, fourth and sixth are
//   unused); Ego_r.pdb and FableWin.pdb name the slot.
// Callees: virtual slot 8 (+0x20) of `this` (StartUpdate, with the parameters), NParticleEngine::GetOneOverTickRate @ 0x00AEAA00 (fld of the float @ 0x01399508),
//          CPSCSplineBase::GetPointAtPos @ 0x00B21940.
// Shape: the frame time is a named float local (called before the count is formed, kept on the FPU); the control-point count is a signed size() converted through
// the dead params slot; the step is `time * (speed / count) * scale`; bounce-and-reverse subtracts, the else arm adds (`step + current`).
#define FABLE_RETAIL_CPSCBASE_GETUPDATESTARTED_PASS27
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#include "engine/CPSCSpline.h"

namespace NParticleEngine {
float FABLE_FASTCALL GetOneOverTickRate();                   // 0x00AEAA00

bool CPSCSpline::GetUpdateParam(C3DVector& dest, unsigned long, float interp, bool, const CParticleUpdateParameters<unsigned long, unsigned long>& params, unsigned long)
{
    if (!GetUpdateStarted())
        StartUpdate(params);
    float frame_time = GetOneOverTickRate();
    float step = frame_time * (SplineAnimSpeed / Spline.GetControlPointCount()) * interp;
    float spline_pos;
    if (SplineBounce && ReverseSpline)
        spline_pos = SplineCurrentPosition - step;
    else
        spline_pos = step + SplineCurrentPosition;
    GetPointAtPos(params, dest, spline_pos, interp);
    return true;
}
}
