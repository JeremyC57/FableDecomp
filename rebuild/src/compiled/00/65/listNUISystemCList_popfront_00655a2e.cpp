// std::list<long>::pop_front() -- STLport 4.6 _list.h: erase(begin())
// Leaf: ?pop_front@?$list@JV?$allocator@J@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655A2E, 22 bytes, thiscall, plain `ret`.
// Identity: the landed CTCCreatureOpinionOfHero::GetHeadPendingDeed 0x00683770 binds this name here for PendingDeeds (std::list<long>); its callee 0x00429B02 is
//   list<long>::erase, bound so by the landed 0x005791B5 and 0x005B43A2. Was the stand-in pop_front(MyList*) with a local list model.
// Form: the landed 0x00655A86 (list<CStatUpdate>::pop_front, the same 22 bytes apart from the call target).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
template <> std::list<long>::iterator std::list<long>::erase(std::list<long>::iterator);   // out of line at 0x00429B02
template void std::list<long>::pop_front();
