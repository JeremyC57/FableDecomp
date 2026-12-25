// std::_Rb_tree of map<int, CCharString>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@HU?$pair@$$CBHVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBHVCCharString@@@std@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@2@@std@@QAE@ABU?$less@H@1@ABV?$allocator@U?$pair@$$CBHVCCharString@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD2D61, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by map<int, CCharString>::map() 0x00CD365E; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x00CD2860.
// Model: the landed 0x00451A9C form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
template std::_Rb_tree<int, std::pair<int const, CCharString>, std::_Select1st<std::pair<int const, CCharString> >, std::less<int>, std::allocator<std::pair<int const, CCharString> > >::_Rb_tree(
    const std::less<int>&, const std::allocator<std::pair<int const, CCharString> >&);
