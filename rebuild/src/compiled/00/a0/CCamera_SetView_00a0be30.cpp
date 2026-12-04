// Leaf: ?SetView@CCamera@@QAEXABVC3DVector@@0@Z
#define FABLE_RETAIL_CCAMERA_SETVIEW
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET_NORMALISE
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#include "engine/CCamera.h"

void CCamera::SetView(const C3DVector& viewDirection, const C3DVector& upDirection)
{
    RHSet.Set(upDirection, viewDirection);
    RHSet.Normalise();
}