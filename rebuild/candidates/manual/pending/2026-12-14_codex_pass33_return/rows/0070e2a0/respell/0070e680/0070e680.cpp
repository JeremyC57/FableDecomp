// Leaf: ?GetPMeshAnims@CAnimateThing@@QBEXPAPAVC3DAnimationBlendState@@0@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CANIMATETHING_CACHE_UPDATE_PASS32
#define FABLE_RETAIL_CANIMATETHING_CALCCACHEDANIMS
#include "engine/CAnimateThing.h"

void CAnimateThing::GetPMeshAnims(C3DAnimationBlendState** panim1, C3DAnimationBlendState** panim2) const
{
    UpdateCachedAnims();
    *panim1 = &StartAnimState;
    *panim2 = &EndAnimState;
}
