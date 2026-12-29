// std::_Rb_tree<int, std::pair<const int, CCharString>, ..>::_Rb_tree(const std::less<int>&, const allocator&) -- STLport 4.6: the base, no nodes, an empty header
// Leaf: ??0?$_Rb_tree@HU?$pair@$$CBHVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBHVCCharString@@@std@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@2@@std@@QAE@ABU?$less@H@1@ABV?$allocator@U?$pair@$$CBHVCCharString@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD2D61. Callee: _Rb_tree_base 0x00CD2860. Caller: std::map<int, CCharString>::map 0x00CD365E.
// Name: the tree of std::map<int, CCharString>, whose constructor the PDBs name.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<int, pair<int const, CCharString>, _Select1st<pair<int const, CCharString> >, less<int>, allocator<pair<int const, CCharString> > >::_Rb_tree(const less<int>&, const allocator<pair<int const, CCharString> >&);
}
