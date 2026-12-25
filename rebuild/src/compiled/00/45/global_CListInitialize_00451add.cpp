// std::_Rb_tree of set<EWeaponClass>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@W4EWeaponClass@@W41@U?$_Identity@W4EWeaponClass@@@std@@U?$less@W4EWeaponClass@@@3@V?$allocator@W4EWeaponClass@@@3@@std@@QAE@ABU?$less@W4EWeaponClass@@@1@ABV?$allocator@W4EWeaponClass@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451ADD, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by set<EWeaponClass>::set() 0x00453572; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x00451303.
// Model: the landed 0x00451A9C form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EWeaponClass.h"
template std::_Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>, std::less<EWeaponClass>, std::allocator<EWeaponClass > >::_Rb_tree(
    const std::less<EWeaponClass>&, const std::allocator<EWeaponClass >&);
