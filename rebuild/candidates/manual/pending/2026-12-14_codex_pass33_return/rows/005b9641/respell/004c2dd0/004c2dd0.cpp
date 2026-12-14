// Leaf: ??0C3DAnimationBlendState@@QAE@XZ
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
inline C3DAnimationBlendState::C3DAnimationBlendState() : Data() {}
// Fidelity: scaffolding, not retail. Both members of the original interpolator are blend states.
// This existing placement-copy instantiation also retains its native deleting destructor at 004c3cd0.
template void std::_Construct<C3DAnimationInterpolator,C3DAnimationInterpolator>(
    C3DAnimationInterpolator*, const C3DAnimationInterpolator&);
// The shared append code also instantiates the default constructor. Emit it here
// via STLport's value-initializing placement construction as a selectable definition.
namespace std {
template<class T> inline void _Construct(T* p) { new(p) T(); }
template void _Construct<C3DAnimationBlendState>(C3DAnimationBlendState*);
}
