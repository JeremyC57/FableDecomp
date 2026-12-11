// Leaf: ??1C3DAnimationTransitionState@@UAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#include "engine/C3DAnimationTransitionState.h"

// Emit the original compiler-generated destructor, as in stock owner 0071B120.
void EmitImplicitDestructor(C3DAnimationTransitionState* state)
{
    state->C3DAnimationTransitionState::~C3DAnimationTransitionState();
}
