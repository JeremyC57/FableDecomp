// Leaf: ?GetAllCombinationAnims@CAnimateThing@@QAEXAAV?$vector@PAVCAnimSet@@V?$allocator@PAVCAnimSet@@@std@@@std@@@Z
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CAnimateThing.h"
void CAnimateThing::GetAllCombinationAnims(std::vector<CAnimSet*>& anims){
 for(std::list<CAnimSet>::iterator it=CurrentAnim.CombinationAnims.begin();it!=CurrentAnim.CombinationAnims.end();++it)anims.push_back(&*it);
 for(std::list<CAnimSet>::iterator it=DelayedAnim.CombinationAnims.begin();it!=DelayedAnim.CombinationAnims.end();++it)anims.push_back(&*it);
}
