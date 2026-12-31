// std::list<CCountedPointer<CVillageTaskPickCrops> >::_M_create_node(const CCountedPointer<CVillageTaskPickCrops>&) -- STLport 4.6: allocate the 16-byte node and copy-construct the value at +8
// Leaf: ?_M_create_node@?$list@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@IAEPAU?$_List_node@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@2@ABV?$CCountedPointer@VCVillageTaskPickCrops@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065F3BC, 33 bytes.
// Callees: malloc 0x00BFEA0E, the copy constructor 0x0065D822. Caller: insert 0x0065FD83 of the same list. Unit in size mode.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CVillageTaskPickCrops;
typedef CCountedPointer<CVillageTaskPickCrops> TItem;
typedef std::list<TItem> TItemList;
extern template CCountedPointer<CVillageTaskPickCrops>::CCountedPointer(const CCountedPointer<CVillageTaskPickCrops>&);   // 0x0065D822, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::_List_node<TItem>* TItemList::_M_create_node(const TItem&);
