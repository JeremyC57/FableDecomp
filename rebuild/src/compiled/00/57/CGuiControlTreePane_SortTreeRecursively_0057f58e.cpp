// std::_List_base<CHeroMarriageInfo>::clear() -- free every node, relink the head
// Leaf: ?clear@?$_List_base@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F58E.
// Identity: landed CTCHeroStats::OnSerialise 0x0057E2F1 binds this spelling; member CTCHeroStats::Marriages is list<CHeroMarriageInfo>.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
template void std::_List_base<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo> >::clear();
