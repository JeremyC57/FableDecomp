// Leaf: ?SetCombatAnimation@CCombatActionBase@@QAEXABV?$vector@PBVCAnimationEntry@@V?$allocator@PBVCAnimationEntry@@@std@@@std@@@Z
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
#include "engine/CCombatActionBase.h"

namespace {
FABLE_FORCEINLINE void AppendAnimation(std::vector<const CAnimationEntry*>& animations, const CAnimationEntry* animation)
{
    animations.push_back(animation);
}
}

void CCombatActionBase::SetCombatAnimation(const std::vector<const CAnimationEntry*>& animations)
{
    CombatAnimations.clear();
    for (std::vector<const CAnimationEntry*>::const_iterator animation = animations.begin();
         animation != animations.end(); ++animation) {
        AppendAnimation(CombatAnimations, *animation);
    }
}
