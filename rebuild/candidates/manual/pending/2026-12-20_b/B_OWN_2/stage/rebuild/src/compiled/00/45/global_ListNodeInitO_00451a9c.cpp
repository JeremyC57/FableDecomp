// std::_Rb_tree<EDamageAttribute, pair<const EDamageAttribute, float>, ...>::_Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@M@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@U?$less@W4EDamageAttribute@@@3@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@@std@@QAE@ABU?$less@W4EDamageAttribute@@@1@ABV?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451A9C, 42 bytes, thiscall, `ret 8`, /Os.
// Type: the only caller is map<EDamageAttribute, float>::map() 0x00453554; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`; a plain std:: spelling.
// Callee: the base constructor 0x004512B6, whose only caller this is.
// Model: the landed 0x004DD501 form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
enum EDamageAttribute;
template std::_Rb_tree<EDamageAttribute, std::pair<const EDamageAttribute, float>, std::_Select1st<std::pair<const EDamageAttribute, float> >,
    std::less<EDamageAttribute>, std::allocator<std::pair<const EDamageAttribute, float> > >::_Rb_tree(const std::less<EDamageAttribute>&,
    const std::allocator<std::pair<const EDamageAttribute, float> >&);
