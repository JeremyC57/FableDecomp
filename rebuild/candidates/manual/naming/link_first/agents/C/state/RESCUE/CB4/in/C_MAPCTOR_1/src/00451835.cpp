// std::_Rb_tree of map<long, CBlendedParticleEffectSet>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@JU?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@U?$_Select1st@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@@std@@QAE@ABU?$less@J@1@ABV?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451835, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by map<long, CBlendedParticleEffectSet>::map() 0x0045336D; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x00450FD5.
// Model: the landed 0x00451A9C form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CBlendedParticleEffectSet.h"
template std::_Rb_tree<long, std::pair<long const, CBlendedParticleEffectSet>, std::_Select1st<std::pair<long const, CBlendedParticleEffectSet> >, std::less<long>, std::allocator<std::pair<long const, CBlendedParticleEffectSet> > >::_Rb_tree(
    const std::less<long>&, const std::allocator<std::pair<long const, CBlendedParticleEffectSet> >&);
