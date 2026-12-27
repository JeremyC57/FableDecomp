// std::_Rb_tree<CWideString, pair<const CWideString, bool> >::_Rb_tree(const less&, const allocator_type&) -- STLport 4.6 _tree.h: an empty tree
// Leaf: ??0?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAE@ABU?$less@VCWideString@@@1@ABV?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485AC5, 42 bytes, `ret 8`, compiled for size. One call, at 0x00486064 in the map's constructor.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. The instance is that of the landed 0x00485AEF, 0x00485E45 and 0x004857E0.
// Callee: _Rb_tree_base 0x004857BC.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)

template std::_Rb_tree<CWideString, std::pair<const CWideString, bool>, std::_Select1st<std::pair<const CWideString, bool> >, std::less<CWideString>, std::allocator<std::pair<const CWideString, bool> > >::_Rb_tree(const std::less<CWideString>&, const std::allocator<std::pair<const CWideString, bool> >&);
