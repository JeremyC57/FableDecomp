// public: struct std::_List_iterator<class CCountedPointer<class CVillageTaskHorn>, struct std::_Nonconst_traits<class CCountedPointer<class CVillageTaskHorn>>> __thiscall std::list<class CCountedPointer<class CVillageTaskHorn>, class std::allocator<class CCountedPointer<class CVillageTaskHorn>>>::insert(struct std::_List_iterator<class CCountedPointer<class CVillageTaskHorn>, struct std::_Nonconst_traits<class CCountedPointer<class CVillageTaskHorn>>>, class CCountedPointer<class CVillageTaskHorn> const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065FD39.
// Leaf: ?insert@?$list@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskHorn@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@2@U32@ABV?$CCountedPointer@VCVillageTaskHorn@@@@@Z
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskHorn;
#pragma optimize("s", on)
template std::_List_iterator<CCountedPointer<CVillageTaskHorn>, std::_Nonconst_traits<CCountedPointer<CVillageTaskHorn> > > std::list<CCountedPointer<CVillageTaskHorn>, std::allocator<CCountedPointer<CVillageTaskHorn> > >::insert(std::_List_iterator<CCountedPointer<CVillageTaskHorn>, std::_Nonconst_traits<CCountedPointer<CVillageTaskHorn> > >, CCountedPointer<CVillageTaskHorn> const &);
