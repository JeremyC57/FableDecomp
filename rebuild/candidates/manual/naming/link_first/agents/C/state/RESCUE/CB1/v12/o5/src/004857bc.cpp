// std::_Rb_tree_base<pair<const CWideString, bool> >::_Rb_tree_base(const allocator_type&) -- STLport 4.6 _tree.h: makes the header node of 0x18 bytes
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBVCWideString@@_N@std@@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004857BC, 22 bytes, `ret 4`, compiled for size. One call, at 0x00485ACC in the tree's constructor.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. The instance is that of the landed 0x00485AEF, 0x00485E45 and 0x004857E0.
// Callee: malloc 0x00BFEA0E.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)

template std::_Rb_tree_base<std::pair<const CWideString, bool>, std::allocator<std::pair<const CWideString, bool> > >::_Rb_tree_base(const std::allocator<std::pair<const CWideString, bool> >&);
