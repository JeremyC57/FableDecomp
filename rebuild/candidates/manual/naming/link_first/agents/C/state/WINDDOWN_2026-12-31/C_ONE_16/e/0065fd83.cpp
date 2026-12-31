// std::list<CCountedPointer<CVillageTaskPickCrops> >::insert(iterator, const CCountedPointer<CVillageTaskPickCrops>&) -- STLport 4.6: make the node and link it before the position
// Leaf: ?insert@?$list@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@2@U32@ABV?$CCountedPointer@VCVillageTaskPickCrops@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065FD83, 74 bytes.
// Callee: _M_create_node 0x0065F3BC. Caller: push_back 0x0066056D of the same list. Unit in size mode.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CVillageTaskPickCrops;
typedef CCountedPointer<CVillageTaskPickCrops> TItem;
typedef std::list<TItem> TItemList;
extern template std::_List_node<TItem>* TItemList::_M_create_node(const TItem&);   // 0x0065F3BC, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template TItemList::iterator TItemList::insert(TItemList::iterator, const TItem&);
