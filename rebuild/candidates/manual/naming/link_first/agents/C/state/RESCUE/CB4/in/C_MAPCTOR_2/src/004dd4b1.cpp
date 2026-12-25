// std::_Rb_tree of map<void*, float>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@PAXU?$pair@QAXM@std@@U?$_Select1st@U?$pair@QAXM@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXM@std@@@2@@std@@QAE@ABU?$less@PAX@1@ABV?$allocator@U?$pair@QAXM@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD4B1, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by map<void*, float>::map() 0x004DF9A0; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x004DBBBA.
// Model: the landed 0x00451A9C form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
template std::_Rb_tree<void*, std::pair<void* const, float>, std::_Select1st<std::pair<void* const, float> >, std::less<void*>, std::allocator<std::pair<void* const, float> > >::_Rb_tree(
    const std::less<void*>&, const std::allocator<std::pair<void* const, float> >&);
