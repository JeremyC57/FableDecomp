// NParticleEngine::CSplinePosParamData::GetClosestParameterisedControlPoints(params, float pos, p0, p1, p2, p3) -- the control-point window for a parametric position: first = (long)(pos * lastIndex), last = first + 1 clamped at the last point, handed to the range overload; returns its result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B214C0, length 97 bytes (`ret 18h`); called from TransformFromPos 0x00B21850 (at 0x00B2187D)
// and 0x00B2171B. Label correction: the catalog's "TransformFromPosition" is the float overload of GetClosestParameterisedControlPoints.
// Callees: the (params, first, last, p0..p3) overload @ 0x00B20D30 (catalog CSplinePosParamData::GetClosestParameterisedControlPoints, 8 params).
// Layout: Ego_r.pdb NParticleEngine::CSplinePosParamData (Spline +4, MaintainSplineShape +8, SplinePosParam +0xc) with the landed
// retail model of 0x00B20B10 / 0x00B21940 (CCardinalSpline = 12-byte CArray<C3DVector> + tension + flag).
// Shape: the last index is a named long (kept in esi and homed in the frame for `fild`), `pos * (float)lastIndex` truncated by __ftol2 (0x00BFEA70).
// Leaf: ?GetClosestParameterisedControlPoints@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@AAE_NABV?$CParticleUpdateParameters@KK@3@MAAVC3DVector@@111@Z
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
    const CParticleUpdateParameters<unsigned long, unsigned long>& params, float pos, C3DVector& start_control_point,
    C3DVector& start_param_point, C3DVector& end_control_point, C3DVector& end_param_point)
{
    long last_index = Spline.GetControlPointCount() - 1;
    long start_pos_id = (long)(pos * (float)last_index);
    long end_pos_id = start_pos_id + 1 < last_index ? start_pos_id + 1 : last_index;
    return GetClosestParameterisedControlPoints(params, start_pos_id, end_pos_id, start_control_point, start_param_point, end_control_point, end_param_point);
}
