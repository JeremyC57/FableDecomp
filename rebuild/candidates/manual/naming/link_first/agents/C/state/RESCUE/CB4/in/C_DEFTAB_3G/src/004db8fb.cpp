// std::_Rb_tree_base of map<EDamageAttribute, CHeroStatIncreaseData>: _Rb_tree_base(const allocator_type&) -- STLport 4.6 tree base constructor: allocate the 0x20-byte header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB8FB, thiscall, `ret 4`, /Os (`and dword ptr [esi],0 ; push 20h ; call malloc`).
// Type: called by the tree constructor 0x004DD25D of map<EDamageAttribute, CHeroStatIncreaseData>; see 0x004EB971. The node is 0x10 bytes plus the value.
// Name: STLport 4.6 _tree.h `_Rb_tree_base(const allocator_type& __a)`.
// Callee: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, expanded).
// Model: the landed 0x004512B6 form (explicit instantiation of the one member).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CHeroStatIncreaseData.h"
#include "engine/EDamageAttribute.h"
template std::_Rb_tree_base<std::pair<EDamageAttribute const, CHeroStatIncreaseData>, std::allocator<std::pair<EDamageAttribute const, CHeroStatIncreaseData> > >::_Rb_tree_base(
    const std::allocator<std::pair<EDamageAttribute const, CHeroStatIncreaseData> >&);
