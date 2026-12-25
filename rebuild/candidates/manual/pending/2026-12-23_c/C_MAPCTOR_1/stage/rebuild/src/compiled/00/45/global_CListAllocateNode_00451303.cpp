// std::_Rb_tree_base of set<EWeaponClass>: _Rb_tree_base(const allocator_type&) -- STLport 4.6 tree base constructor: allocate the 0x14-byte header node
// Leaf: ??0?$_Rb_tree_base@W4EWeaponClass@@V?$allocator@W4EWeaponClass@@@std@@@std@@QAE@ABV?$allocator@W4EWeaponClass@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451303, thiscall, `ret 4`, /Os (`and dword ptr [esi],0 ; push 14h ; call malloc`).
// Type: called by the tree constructor 0x00451ADD of set<EWeaponClass>; see 0x00453572. The node is 0x10 bytes plus the value.
// Name: STLport 4.6 _tree.h `_Rb_tree_base(const allocator_type& __a)`.
// Callee: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, expanded).
// Model: the landed 0x004512B6 form (explicit instantiation of the one member).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EWeaponClass.h"
template std::_Rb_tree_base<EWeaponClass, std::allocator<EWeaponClass > >::_Rb_tree_base(
    const std::allocator<EWeaponClass >&);
