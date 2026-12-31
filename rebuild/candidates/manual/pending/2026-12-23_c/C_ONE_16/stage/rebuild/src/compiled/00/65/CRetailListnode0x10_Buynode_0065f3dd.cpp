// std::list<CCountedPointer<CVillageTaskSecuritySweep> >::_M_create_node(const CCountedPointer<CVillageTaskSecuritySweep>&) -- STLport 4.6: allocate the 16-byte node and copy-construct the value at +8
// Leaf: ?_M_create_node@?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@IAEPAU?$_List_node@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@2@ABV?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065F3DD, 33 bytes.
// Callees: malloc 0x00BFEA0E, the copy constructor 0x0065D8D0. Caller: insert 0x0065FDA8 of the same list. Unit in size mode.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CVillageTaskSecuritySweep;
typedef CCountedPointer<CVillageTaskSecuritySweep> TItem;
typedef std::list<TItem> TItemList;
extern template CCountedPointer<CVillageTaskSecuritySweep>::CCountedPointer(const CCountedPointer<CVillageTaskSecuritySweep>&);   // 0x0065D8D0, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::_List_node<TItem>* TItemList::_M_create_node(const TItem&);
