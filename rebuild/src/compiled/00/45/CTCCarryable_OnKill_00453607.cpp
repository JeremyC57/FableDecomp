// std::_Rb_tree<long, pair<const long, CCharString>, ...>::clear() -- STLport 4.6: erase every node, then reset the header to the empty state
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBJVCCharString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453607, 41 bytes, thiscall, size TU.
// Identity: the landed 0x00472896 binds this name here. It calls 0x00451B4B, the _M_erase of the map<long, CCharString> tree. The twin 0x00CD2DDC belongs to the map<int, CCharString> tree.
// Form: explicit instantiation of the shared stlport/fable_map.h template.
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
// the size pragma follows the includes (GOTCHAS 624, sheet TREE_ITER_NE): template members take the state at end of file, inline members of the headers stay speed
#pragma optimize("s", on)
template void std::_Rb_tree<long, std::pair<long const, CCharString>, std::_Select1st<std::pair<long const, CCharString> >, std::less<long>, std::allocator<std::pair<long const, CCharString> > >::clear();
