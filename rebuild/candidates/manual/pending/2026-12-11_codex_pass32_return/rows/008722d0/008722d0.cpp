// Leaf: ?UpdateStringLength@CStringAndCageBase@NCameraModes@@ABE_NAAVC3DVector@@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_NCAMERAMODES_UPDATESTRINGLENGTH_PASS32
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS_MORE
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS_MORE2
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ORIGINAL_SUM_PASS23
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_OUTOFLINE
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_AVERAGE_PAREN
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_AVERAGE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include <math.h>
#pragma intrinsic(sqrt)
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CStringAndCageBase.h"
namespace NCameraModes {
bool CStringAndCageBase::UpdateStringLength(C3DVector& pos) const
{
    const C3DVector centre = GetObservedThing()->GetPos();
    const C3DVector delta = pos - centre;
    const float distance = delta.GetMagnitude2D();
    const float length = CurrentStringLength;
    if (distance > length) {
        pos = centre + C3DVector(delta.X, delta.Y, 0.0f) * length / distance;
        return true;
    }
    if (IsDriftToMaxStringLength()) {
        const float drift = GetCamTools().GetRollingAverage(distance, length, 10.0f);
        pos = centre + C3DVector(delta.X, delta.Y, 0.0f) * drift / distance;
        return true;
    }
    return false;
}
}
