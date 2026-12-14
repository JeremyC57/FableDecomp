// Leaf: ?GetInterpolatedMeshAnim@CAnimateThing@@QBEXAAVC3DAnimationBlendState@@M@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CANIMATETHING_CACHE_UPDATE_PASS32
#define FABLE_RETAIL_CANIMATETHING_CALCCACHEDANIMS
#define FABLE_RETAIL_CANIMATETHING_MESHANIMS
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SETINTERPOLATE
#include "engine/CAnimateThing.h"

void CAnimateThing::GetInterpolatedMeshAnim(C3DAnimationBlendState& blend, float interpolate) const
{
    UpdateCachedAnims();
    blend.SetInterpolate(StartAnimState, EndAnimState, interpolate);
}

