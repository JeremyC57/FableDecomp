// Leaf: ?RemoveAllAnimsWithTypeFlags@CAnimateThing@@QAEXK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMATETHING_TYPE_FLAGS_PASS33
#include "engine/CAnimateThing.h"

void CAnimateThing::RemoveAllAnimsWithTypeFlags(unsigned long flags)
{
    CurrentAnim.CombinationAnims.remove_if(CAnimSet::CHasTypeFlags(flags));
    DelayedAnim.CombinationAnims.remove_if(CAnimSet::CHasTypeFlags(flags));
}
