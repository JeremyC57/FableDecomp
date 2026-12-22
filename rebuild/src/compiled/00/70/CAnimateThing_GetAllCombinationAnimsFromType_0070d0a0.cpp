// CAnimateThing::GetAllCombinationAnimsFromType(long type, vector<CAnimSet*>& results) -- append the address of every combination anim set of the given type to a caller vector
// Leaf: ?GetAllCombinationAnimsFromType@CAnimateThing@@QAEXJAAV?$vector@PAVCAnimSet@@V?$allocator@PAVCAnimSet@@@std@@@std@@@Z
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CAnimateThing.h"
void CAnimateThing::GetAllCombinationAnimsFromType(long type, std::vector<CAnimSet*>& results)
{
    for (std::list<CAnimSet>::iterator it = CurrentAnim.CombinationAnims.begin(); it != CurrentAnim.CombinationAnims.end(); ++it)
        if (it->GetType() == type)
            results.push_back(&*it);
}
