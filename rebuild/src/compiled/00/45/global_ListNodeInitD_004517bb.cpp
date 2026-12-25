// std::_Rb_tree of map<CCharString, EGameAction>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@QAE@ABU?$less@VCCharString@@@1@ABV?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004517BB, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by map<CCharString, EGameAction>::map() 0x00454AEF; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x00450F2C.
// Model: the landed 0x00451A9C form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/EGameAction.h"
template std::_Rb_tree<CCharString, std::pair<CCharString const, EGameAction>, std::_Select1st<std::pair<CCharString const, EGameAction> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, EGameAction> > >::_Rb_tree(
    const std::less<CCharString>&, const std::allocator<std::pair<CCharString const, EGameAction> >&);
