// std::_Rb_tree_base of map<CComponent*, CComponent*>: _Rb_tree_base(const allocator_type&) -- STLport 4.6 tree base constructor: allocate the 0x18-byte header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B1CE5, thiscall, `ret 4`, /Os (`and dword ptr [esi],0 ; push 18h ; call malloc`).
// Type: called by the tree constructor 0x005B21CA of map<CComponent*, CComponent*>; see 0x005B2747. The node is 0x10 bytes plus the value.
// Name: STLport 4.6 _tree.h `_Rb_tree_base(const allocator_type& __a)`.
// Callee: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, expanded).
// Model: the landed 0x004512B6 form (explicit instantiation of the one member).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; class CList; }
template std::_Rb_tree_base<std::pair<NUISystem::CComponent* const, NUISystem::CComponent*>, std::allocator<std::pair<NUISystem::CComponent* const, NUISystem::CComponent*> > >::_Rb_tree_base(
    const std::allocator<std::pair<NUISystem::CComponent* const, NUISystem::CComponent*> >&);
