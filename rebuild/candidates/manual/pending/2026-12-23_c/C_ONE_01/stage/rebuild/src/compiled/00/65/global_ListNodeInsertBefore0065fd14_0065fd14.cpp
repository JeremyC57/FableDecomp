// Leaf: ?insert@?$list@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskTorch@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@2@U32@ABV?$CCountedPointer@VCVillageTaskTorch@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065FD14.
// Form: as row 0x0065FD39 (the same template function, other types), shared headers.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskTorch;
#pragma optimize("s", on)
template std::_List_iterator<CCountedPointer<CVillageTaskTorch>, std::_Nonconst_traits<CCountedPointer<CVillageTaskTorch> > > std::list<CCountedPointer<CVillageTaskTorch>, std::allocator<CCountedPointer<CVillageTaskTorch> > >::insert(std::_List_iterator<CCountedPointer<CVillageTaskTorch>, std::_Nonconst_traits<CCountedPointer<CVillageTaskTorch> > >, CCountedPointer<CVillageTaskTorch> const &);
