// std::_Rb_tree_base<pair<const EDamageAttribute, float>, allocator<...> >::_Rb_tree_base(const allocator_type&) -- STLport 4.6 tree base
//   constructor: allocate the 0x18-byte header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBW4EDamageAttribute@@M@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004512B6, thiscall, `ret 4`, /Os (`and dword ptr [esi],0 ; push 18h ; call malloc`).
// Type: the only caller is the tree constructor 0x00451A9C of map<EDamageAttribute, float>; see 0x00453554.
// Name: STLport 4.6 _tree.h `_Rb_tree_base(const allocator_type& __a)`; a plain std:: spelling.
// Callee: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, expanded).
// Model: the landed 0x004DBC16 form (explicit instantiation of the one member).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
enum EDamageAttribute;
template std::_Rb_tree_base<std::pair<const EDamageAttribute, float>, std::allocator<std::pair<const EDamageAttribute, float> > >::_Rb_tree_base(
    const std::allocator<std::pair<const EDamageAttribute, float> >&);
