// Leaf: ?RemoveCombinationAnim@CAnimateThing@@QAEXPBVCAnimSet@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_REMOVE_PREDICATES_PASS33
#include "engine/CAnimateThing.h"

void CAnimateThing::RemoveCombinationAnim(const CAnimSet* anim)
{
    CurrentAnim.CombinationAnims.remove_if(CPointersEquivalent<const CAnimSet>(anim));
    DelayedAnim.CombinationAnims.remove_if(CPointersEquivalent<const CAnimSet>(anim));
}
