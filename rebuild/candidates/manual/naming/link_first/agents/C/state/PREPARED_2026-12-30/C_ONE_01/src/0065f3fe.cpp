// Leaf: ?_M_create_node@?$list@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@std@@IAEPAU?$_List_node@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@2@ABV?$CCountedPointer@VCVillageTaskCarryCrate@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F3FE.
// Form: as row 0x0065F37A (the same template function, other types), shared headers.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskCarryCrate;
#pragma optimize("s", on)
template std::_List_node<CCountedPointer<CVillageTaskCarryCrate> > * std::list<CCountedPointer<CVillageTaskCarryCrate>, std::allocator<CCountedPointer<CVillageTaskCarryCrate> > >::_M_create_node(CCountedPointer<CVillageTaskCarryCrate> const &);
