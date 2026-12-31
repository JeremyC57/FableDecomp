// std::list<CCountedPointer<CVillageTaskPatrol> >::push_back(const CCountedPointer<CVillageTaskPatrol>&) -- STLport 4.6: insert(end(), x)
// Leaf: ?push_back@?$list@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCVillageTaskPatrol@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00660553, 26 bytes.
// Callee: insert 0x0065FD5E, with the iterator copied into its argument slot. Unit in size mode with a frame pointer.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CVillageTaskPatrol;
typedef CCountedPointer<CVillageTaskPatrol> TItem;
typedef std::list<TItem> TItemList;
extern template TItemList::iterator TItemList::insert(TItemList::iterator, const TItem&);   // 0x0065FD5E, called
#ifdef _MSC_VER
#pragma optimize("s", on)
#pragma optimize("y", off)
#endif
template void TItemList::push_back(const TItem&);
