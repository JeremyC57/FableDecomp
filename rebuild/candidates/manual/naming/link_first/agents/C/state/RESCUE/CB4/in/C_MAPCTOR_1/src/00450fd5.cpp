// std::_Rb_tree_base of map<long, CBlendedParticleEffectSet>: _Rb_tree_base(const allocator_type&) -- STLport 4.6 tree base constructor: allocate the 0x24-byte header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@V?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00450FD5, thiscall, `ret 4`, /Os (`and dword ptr [esi],0 ; push 24h ; call malloc`).
// Type: called by the tree constructor 0x00451835 of map<long, CBlendedParticleEffectSet>; see 0x0045336D. The node is 0x10 bytes plus the value.
// Name: STLport 4.6 _tree.h `_Rb_tree_base(const allocator_type& __a)`.
// Callee: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, expanded).
// Model: the landed 0x004512B6 form (explicit instantiation of the one member).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CBlendedParticleEffectSet.h"
template std::_Rb_tree_base<std::pair<long const, CBlendedParticleEffectSet>, std::allocator<std::pair<long const, CBlendedParticleEffectSet> > >::_Rb_tree_base(
    const std::allocator<std::pair<long const, CBlendedParticleEffectSet> >&);
