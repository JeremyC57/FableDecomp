// std::_Rb_tree of map<EOpinion, float>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@W4EOpinion@@U?$pair@$$CBW4EOpinion@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOpinion@@M@std@@@3@U?$less@W4EOpinion@@@3@V?$allocator@U?$pair@$$CBW4EOpinion@@M@std@@@3@@std@@QAE@ABU?$less@W4EOpinion@@@1@ABV?$allocator@U?$pair@$$CBW4EOpinion@@M@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451A1A, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by map<EOpinion, float>::map() 0x004534C4; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x0045121C.
// Model: the landed 0x00451A9C form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EOpinion.h"
template std::_Rb_tree<EOpinion, std::pair<EOpinion const, float>, std::_Select1st<std::pair<EOpinion const, float> >, std::less<EOpinion>, std::allocator<std::pair<EOpinion const, float> > >::_Rb_tree(
    const std::less<EOpinion>&, const std::allocator<std::pair<EOpinion const, float> >&);
