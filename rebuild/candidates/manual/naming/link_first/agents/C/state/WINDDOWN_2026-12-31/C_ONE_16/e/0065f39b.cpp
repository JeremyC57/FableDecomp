// std::list<CCountedPointer<CVillageTaskPatrol> >::_M_create_node(const CCountedPointer<CVillageTaskPatrol>&) -- STLport 4.6: allocate the 16-byte node and copy-construct the value at +8
// Leaf: ?_M_create_node@?$list@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@IAEPAU?$_List_node@V?$CCountedPointer@VCVillageTaskPatrol@@@@@2@ABV?$CCountedPointer@VCVillageTaskPatrol@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065F39B, 33 bytes.
// Callees: malloc 0x00BFEA0E, the copy constructor 0x0065D806. Caller: insert 0x0065FD5E of the same list. Unit in size mode.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CVillageTaskPatrol;
typedef CCountedPointer<CVillageTaskPatrol> TItem;
typedef std::list<TItem> TItemList;
extern template CCountedPointer<CVillageTaskPatrol>::CCountedPointer(const CCountedPointer<CVillageTaskPatrol>&);   // 0x0065D806, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::_List_node<TItem>* TItemList::_M_create_node(const TItem&);
