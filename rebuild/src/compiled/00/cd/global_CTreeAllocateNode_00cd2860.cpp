// std::_Rb_tree_base<std::pair<const int, CCharString>, allocator>::_Rb_tree_base(const allocator&) -- STLport 4.6: allocates the header node of the tree
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBHVCCharString@@@std@@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBHVCCharString@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD2860. Caller: the constructor of the tree 0x00CD2D61.
// Name: the base of std::map<int, CCharString>, whose constructor 0x00CD365E the PDBs name.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree_base<pair<int const, CCharString>, allocator<pair<int const, CCharString> > >::_Rb_tree_base(const allocator<pair<int const, CCharString> >&);
}
