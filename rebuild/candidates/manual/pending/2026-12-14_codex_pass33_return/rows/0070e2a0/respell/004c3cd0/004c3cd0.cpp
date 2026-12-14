// Leaf: ??_GC3DAnimationBlendState@@UAEPAXI@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationInterpolator.h"
// A placement copy of the actual two-state interpolator emits its blend member special functions.
template void std::_Construct<C3DAnimationInterpolator,C3DAnimationInterpolator>(
    C3DAnimationInterpolator*, const C3DAnimationInterpolator&);
