// Leaf: ??1C3DAnimationTransitionState@@UAE@XZ
// Flags: /O2 /Oy /W3 
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationTransitionState.h"

// The native deleting destructor at 007108E0 invokes the implicit complete
// destructor directly. A translation-unit-local qualified call requests that
// same entry point without constructing a second transition vtable.
namespace {
template<class T> inline void DestroyInPlace(T* value)
{
    value->T::~T();
}
template void DestroyInPlace<C3DAnimationTransitionState>(C3DAnimationTransitionState*);
}
