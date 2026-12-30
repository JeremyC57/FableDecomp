// Leaf: ?_M_create_node@?$list@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@IAEPAU?$_List_node@V?$CCountedPointer@VCVillageTaskTorch@@@@@2@ABV?$CCountedPointer@VCVillageTaskTorch@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F359.
// Form: as row 0x0065F37A (the same template function, other types), shared headers.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskTorch;
#pragma optimize("s", on)
template std::_List_node<CCountedPointer<CVillageTaskTorch> > * std::list<CCountedPointer<CVillageTaskTorch>, std::allocator<CCountedPointer<CVillageTaskTorch> > >::_M_create_node(CCountedPointer<CVillageTaskTorch> const &);
