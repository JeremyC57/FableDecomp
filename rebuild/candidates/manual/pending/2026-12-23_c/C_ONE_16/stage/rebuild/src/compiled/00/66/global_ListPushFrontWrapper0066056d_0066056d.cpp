// std::list<CCountedPointer<CVillageTaskPickCrops> >::push_back(const CCountedPointer<CVillageTaskPickCrops>&) -- STLport 4.6: insert(end(), x)
// Leaf: ?push_back@?$list@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCVillageTaskPickCrops@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066056D, 26 bytes.
// Callee: insert 0x0065FD83, with the iterator copied into its argument slot. Unit in size mode with a frame pointer.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CVillageTaskPickCrops;
typedef CCountedPointer<CVillageTaskPickCrops> TItem;
typedef std::list<TItem> TItemList;
extern template TItemList::iterator TItemList::insert(TItemList::iterator, const TItem&);   // 0x0065FD83, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#pragma optimize("y", off)
#endif
template void TItemList::push_back(const TItem&);
