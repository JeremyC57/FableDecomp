// std::_Rb_tree of map<CComponent*, CComponent*>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B21CA, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by map<CComponent*, CComponent*>::map() 0x005B2747; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x005B1CE5.
// Model: the landed 0x00451A9C form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; class CList; }
template std::_Rb_tree<NUISystem::CComponent*, std::pair<NUISystem::CComponent* const, NUISystem::CComponent*>, std::_Select1st<std::pair<NUISystem::CComponent* const, NUISystem::CComponent*> >, std::less<NUISystem::CComponent*>, std::allocator<std::pair<NUISystem::CComponent* const, NUISystem::CComponent*> > >::_Rb_tree(
    const std::less<NUISystem::CComponent*>&, const std::allocator<std::pair<NUISystem::CComponent* const, NUISystem::CComponent*> >&);
