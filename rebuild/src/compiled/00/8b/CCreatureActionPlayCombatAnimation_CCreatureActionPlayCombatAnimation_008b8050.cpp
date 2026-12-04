// Leaf: ??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@_N@Z
#define FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_PLAY_COMBAT_ANIMATION_ENTRY
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/C3DVector.h"
#include "engine/CCreatureAction_PlayCombatAnimation.h"

CCreatureAction_PlayCombatAnimation::CCreatureAction_PlayCombatAnimation(CThingCreatureBase& owner,
    const CAnimationEntry& animation, bool usePhysics)
    : CCombatActionBase(owner, 50, CSoundPair()), FaceTarget(false),
      UsePhysics(usePhysics), AlwaysUseMovementInAnim(false)
{
    CombatAnimations.push_back(&animation);
}

CCreatureActionBase* CCreatureAction_PlayCombatAnimation::Clone() const
{
    return new CCreatureAction_PlayCombatAnimation(*this);
}
