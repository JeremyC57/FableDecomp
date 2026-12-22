// std::_List_base<CHeroMarriageInfo>::_List_base(const allocator&) -- STLport 4.6 _list.h constructor: allocate the head node and link it to itself
// Leaf: ??0?$_List_base@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAE@ABV?$allocator@VCHeroMarriageInfo@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057FDA2, `ret 4`, size-optimised unit.
// Identity: the constructor of CTCHeroStats 0x0057CDB5 calls it for the member Marriages, list<CHeroMarriageInfo> (Ego_r.pdb); the destructor of the same instance is 0x0057FDBD.
// Form of the landed 0x0042AB58. Was a stand-in on untyped pointers.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
template std::_List_base<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo> >::_List_base(const std::allocator<CHeroMarriageInfo>&);
