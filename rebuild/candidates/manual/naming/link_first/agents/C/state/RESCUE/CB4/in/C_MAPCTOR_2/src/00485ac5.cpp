// std::_Rb_tree of map<CWideString, bool>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAE@ABU?$less@VCWideString@@@1@ABV?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485AC5, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by map<CWideString, bool>::map() 0x00486055; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x004857BC.
// Model: the landed 0x00451A9C form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
template std::_Rb_tree<CWideString, std::pair<CWideString const, bool>, std::_Select1st<std::pair<CWideString const, bool> >, std::less<CWideString>, std::allocator<std::pair<CWideString const, bool> > >::_Rb_tree(
    const std::less<CWideString>&, const std::allocator<std::pair<CWideString const, bool> >&);
