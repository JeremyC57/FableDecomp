// C3DAnimationTransitionState::FindDominantAnimation @ 0x00710540
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005b9641/respell/00710540 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
