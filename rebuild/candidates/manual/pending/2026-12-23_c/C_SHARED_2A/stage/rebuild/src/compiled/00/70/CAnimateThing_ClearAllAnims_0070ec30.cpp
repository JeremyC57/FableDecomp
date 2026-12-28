// CAnimateThing::ClearAllAnims() -- clear the current animation, fill the queue with three empty delayed animations, clear the delayed animation
// Leaf: ?ClearAllAnims@CAnimateThing@@QAEXXZ
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CANIMATETHING_CTOR_PASS26
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_CTOR_BODY_PASS26
#define FABLE_RETAIL_CANIMFROMFILEINFO_CTOR_PASS26
#define FABLE_RETAIL_CANIMATETHING_CLEARALLANIMS
#define FABLE_RETAIL_CANIMSET_CLEAR
#include "engine/CAnimateThing.h"

void CAnimateThing::ClearAllAnims()
{
    CurrentAnim.MainAnimSet.Clear();
    CurrentAnim.TransitionAnimSets.clear();
    CurrentAnim.CombinationAnims.clear();
    DelayedAnimQueue.clear();
    while (DelayedAnimQueue.size() != 3)
        DelayedAnimQueue.push_back(CDelayedAnimation());
    DelayedAnim.CombinationAnims.clear();
}
