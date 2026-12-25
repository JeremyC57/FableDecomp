// std::_Rb_tree of map<EClothingSuitPart, long>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@J@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@@std@@QAE@ABU?$less@W4EClothingSuitPart@@@1@ABV?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD12F, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by map<EClothingSuitPart, long>::map() 0x004DF7FF; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x004DB7BE.
// Model: the landed 0x00451A9C form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EClothingSuitPart.h"
template std::_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, long>, std::_Select1st<std::pair<EClothingSuitPart const, long> >, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, long> > >::_Rb_tree(
    const std::less<EClothingSuitPart>&, const std::allocator<std::pair<EClothingSuitPart const, long> >&);
