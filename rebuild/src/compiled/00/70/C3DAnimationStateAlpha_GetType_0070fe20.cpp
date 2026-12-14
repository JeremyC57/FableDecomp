//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/0070fe20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetType@C3DAnimationStateAlpha@@UBE?AW4EType@C3DAnimationStateBase@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONSTATE_ACCESSORS
#define FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32
#include "engine/C3DAnimationStateAlpha.h"

C3DAnimationStateBase::EType C3DAnimationStateAlpha::GetType() const
{
    return TYPE_ANIMATION_STATE_ALPHA;
}
