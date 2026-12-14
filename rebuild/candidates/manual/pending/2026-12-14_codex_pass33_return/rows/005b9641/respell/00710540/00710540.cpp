// Leaf: ?FindDominantAnimation@C3DAnimationTransitionState@@UBEABVC3DAnimationState@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#include "engine/C3DAnimationTransitionState.h"
const C3DAnimationState& C3DAnimationTransitionState::FindDominantAnimation() const
{
    if (Progress<=0.5f)
        return StartState->FindFirstAnimation();
    return EndState->FindFirstAnimation();
}
