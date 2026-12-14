// Leaf: ?AddCombinationBlend@C3DAnimationBlendState@@QAEXABVC3DAnimationStateAlpha@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_ADDCOMBINATIONBLEND
#include "engine/C3DAnimationBlendState.h"
namespace std {template<> void vector<C3DAnimationStateAlpha>::push_back(const C3DAnimationStateAlpha&);}
void C3DAnimationBlendState::AddCombinationBlend(const C3DAnimationStateAlpha& blend) {
    MakeOwnCopyOfData();
    Data->CombinationBlends.push_back(blend);
}
