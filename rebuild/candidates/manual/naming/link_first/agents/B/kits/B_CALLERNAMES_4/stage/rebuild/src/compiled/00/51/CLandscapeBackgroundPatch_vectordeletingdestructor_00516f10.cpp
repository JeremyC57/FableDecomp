// std::pair<CThingBuilding* const, std::list<CThingAICreature*> >::`scalar deleting destructor'(unsigned int flags) -- release the list, then free the pair when flags & 1
// Leaf: ??_G?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00516F10, `ret 4`. The list sits at +4; its base destructor is 0x004AB4F0.
// Identity: the value type of the building trees of CWorldMap (its neighbours are members of the same trees); inferred from the
//   body and the address, no direct reference.
// Shape: VC7.1 routes an explicit `p->~T()` through the scalar deleting destructor with flags 0.
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY   // 0x004AB4F0
#include "stlport/fable_containers.h"
class CThingBuilding;
class CThingAICreature;
typedef std::pair<CThingBuilding* const, std::list<CThingAICreature*> > TValue;
template void std::_Destroy<TValue>(TValue*);
