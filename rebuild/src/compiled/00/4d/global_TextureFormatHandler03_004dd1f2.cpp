// std::_Rb_tree<long, pair<const long, CDefString>, ...>::_Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@JU?$pair@$$CBJVCDefString@@@std@@U?$_Select1st@U?$pair@$$CBJVCDefString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@2@@std@@QAE@ABU?$less@J@1@ABV?$allocator@U?$pair@$$CBJVCDefString@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD1F2, 42 bytes, thiscall, `ret 8`, /Os.
// Type: the only caller is map<long, CDefString>::map() 0x004DF84E; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`; a plain std:: spelling.
// Callee: the base constructor 0x004DB8B3, whose only caller this is.
// Model: the landed 0x004DD501 form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CDefString.h"
template std::_Rb_tree<long, std::pair<const long, CDefString>, std::_Select1st<std::pair<const long, CDefString> >,
    std::less<long>, std::allocator<std::pair<const long, CDefString> > >::_Rb_tree(const std::less<long>&,
    const std::allocator<std::pair<const long, CDefString> >&);
