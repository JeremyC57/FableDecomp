// std::_Rb_tree_base<pair<const long, CDefString>, allocator<...> >::_Rb_tree_base(const allocator_type&) -- STLport 4.6 tree base
//   constructor: allocate the 0x18-byte header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBJVCDefString@@@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBJVCDefString@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB8B3, thiscall, `ret 4`, /Os (`and dword ptr [esi],0 ; push 18h ; call malloc`).
// Type: the only caller is the tree constructor 0x004DD1F2 of map<long, CDefString>; see 0x004DF84E.
// Name: STLport 4.6 _tree.h `_Rb_tree_base(const allocator_type& __a)`; a plain std:: spelling.
// Callee: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, expanded).
// Model: the landed 0x004DBC16 form (explicit instantiation of the one member).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CDefString.h"
template std::_Rb_tree_base<std::pair<const long, CDefString>, std::allocator<std::pair<const long, CDefString> > >::_Rb_tree_base(
    const std::allocator<std::pair<const long, CDefString> >&);
