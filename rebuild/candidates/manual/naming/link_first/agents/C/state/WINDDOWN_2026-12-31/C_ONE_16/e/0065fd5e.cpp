// std::list<CCountedPointer<CVillageTaskPatrol> >::insert(iterator, const CCountedPointer<CVillageTaskPatrol>&) -- STLport 4.6: make the node and link it before the position
// Leaf: ?insert@?$list@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskPatrol@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@2@U32@ABV?$CCountedPointer@VCVillageTaskPatrol@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065FD5E, 111 bytes.
// Callee: _M_create_node 0x0065F39B. Caller: push_back 0x00660553 of the same list. Unit in size mode.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CVillageTaskPatrol;
typedef CCountedPointer<CVillageTaskPatrol> TItem;
typedef std::list<TItem> TItemList;
extern template std::_List_node<TItem>* TItemList::_M_create_node(const TItem&);   // 0x0065F39B, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template TItemList::iterator TItemList::insert(TItemList::iterator, const TItem&);
