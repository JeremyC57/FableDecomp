// std::list<CCountedPointer<CVillageTaskSecuritySweep> >::insert(iterator, const CCountedPointer<CVillageTaskSecuritySweep>&) -- STLport 4.6: make the node and link it before the position
// Leaf: ?insert@?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@2@U32@ABV?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065FDA8, 37 bytes.
// Callee: _M_create_node 0x0065F3DD. Unit in size mode.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CVillageTaskSecuritySweep;
typedef CCountedPointer<CVillageTaskSecuritySweep> TItem;
typedef std::list<TItem> TItemList;
extern template std::_List_node<TItem>* TItemList::_M_create_node(const TItem&);   // 0x0065F3DD, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template TItemList::iterator TItemList::insert(TItemList::iterator, const TItem&);
