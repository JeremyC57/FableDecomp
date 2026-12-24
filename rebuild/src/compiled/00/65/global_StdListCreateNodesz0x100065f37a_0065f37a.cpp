// protected: struct std::_List_node<class CCountedPointer<class CVillageTaskHorn>> * __thiscall std::list<class CCountedPointer<class CVillageTaskHorn>, class std::allocator<class CCountedPointer<class CVillageTaskHorn>>>::_M_create_node(class CCountedPointer<class CVillageTaskHorn> const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065F37A.
// Leaf: ?_M_create_node@?$list@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@IAEPAU?$_List_node@V?$CCountedPointer@VCVillageTaskHorn@@@@@2@ABV?$CCountedPointer@VCVillageTaskHorn@@@@@Z
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskHorn;
#pragma optimize("s", on)
template std::_List_node<CCountedPointer<CVillageTaskHorn> > * std::list<CCountedPointer<CVillageTaskHorn>, std::allocator<CCountedPointer<CVillageTaskHorn> > >::_M_create_node(CCountedPointer<CVillageTaskHorn> const &);
