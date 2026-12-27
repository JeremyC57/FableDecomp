// std::_Rb_tree_base of map<long, CComboMultiplierData>: _Rb_tree_base(const allocator_type&) -- STLport 4.6 tree base constructor: allocate the 0x28-byte header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBJVCComboMultiplierData@@@std@@V?$allocator@U?$pair@$$CBJVCComboMultiplierData@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBJVCComboMultiplierData@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB8D7, thiscall, `ret 4`, /Os (`and dword ptr [esi],0 ; push 28h ; call malloc`).
// Type: called by the tree constructor 0x004DD233 of map<long, CComboMultiplierData>; see 0x004EB953. The node is 0x10 bytes plus the value.
// Name: STLport 4.6 _tree.h `_Rb_tree_base(const allocator_type& __a)`.
// Callee: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, expanded).
// Model: the landed 0x004512B6 form (explicit instantiation of the one member).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CComboMultiplierData.h"
template std::_Rb_tree_base<std::pair<long const, CComboMultiplierData>, std::allocator<std::pair<long const, CComboMultiplierData> > >::_Rb_tree_base(
    const std::allocator<std::pair<long const, CComboMultiplierData> >&);
