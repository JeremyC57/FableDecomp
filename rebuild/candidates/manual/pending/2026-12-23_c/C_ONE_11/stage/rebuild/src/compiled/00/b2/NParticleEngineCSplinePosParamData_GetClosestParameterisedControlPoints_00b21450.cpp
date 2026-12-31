// NParticleEngine::CSplinePosParamData::GetClosestParameterisedControlPoints(params, long index, p0, p1, p2, p3) -- the control-point window around index (index-1 clamped at 0 .. index+1 clamped at the last point) handed to the range overload; returns its result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B21450, length 97 bytes (`ret 18h`); called by TransformFromIndex 0x00B218B0.
// Callees: the (params, first, last, p0..p3) overload @ 0x00B20D30 (catalog CSplinePosParamData::GetClosestParameterisedControlPoints, 8 params).
// Layout: Ego_r.pdb NParticleEngine::CSplinePosParamData (Spline +4, MaintainSplineShape +8, SplinePosParam +0xc) with the landed
// retail model of 0x00B20B10 / 0x00B21940 (CCardinalSpline = 12-byte CArray<C3DVector> + tension + flag).
// Shape: `index - 1 > 0 ? index - 1 : 0` is VC's branchless `setle ; dec ; and`; the upper clamp a signed compare and branch.
// Leaf: ?GetClosestParameterisedControlPoints@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@AAE_NABV?$CParticleUpdateParameters@KK@3@JAAVC3DVector@@111@Z
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CPSCSPLINEBASE_CLOSEST_PASS29
#define FABLE_RETAIL_CPSCSPLINEBASE_CLOSEST_BY_INDEX_OR_POS_ONE
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_UPDATE_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/CPSCSplineBase.h"
#include "engine/CParticleUpdateParameters.h"

bool NParticleEngine::CPSCSplineBase::CSplinePosParamData::GetClosestParameterisedControlPoints(
    const CParticleUpdateParameters<unsigned long, unsigned long>& params, long index, C3DVector& start_control_point,
    C3DVector& start_param_point, C3DVector& end_control_point, C3DVector& end_param_point)
{
    long last_index = Spline.GetControlPointCount() - 1;
    long start_pos_id = index - 1 > 0 ? index - 1 : 0;
    long end_pos_id = index + 1 < last_index ? index + 1 : last_index;
    return GetClosestParameterisedControlPoints(params, start_pos_id, end_pos_id, start_control_point, start_param_point, end_control_point, end_param_point);
}
