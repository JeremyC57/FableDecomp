// std::list<CHeroMarriageInfo>::push_back(const CHeroMarriageInfo& x) -- insert(end(), x)
// Leaf: ?push_back@?$list@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXABVCHeroMarriageInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0058056F; size-optimised frame-pointer TU.
// Identity: STLport 4.6 _list.h; calls list<CHeroMarriageInfo>::insert 0x0057FD7D; called by the CHeroMarriageInfo back-inserter copy 0x005810DA.
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR
#define FABLE_RETAIL_STLP_LIST
#include <new>
#include "engine/CHeroMarriageInfo.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma optimize("y", off)

namespace std { template <> list<CHeroMarriageInfo>::iterator list<CHeroMarriageInfo>::insert(iterator, const CHeroMarriageInfo&); }   // 0x0057FD7D, declared: no copy of it here

template void std::list<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo> >::push_back(const CHeroMarriageInfo&);
