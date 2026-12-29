// std::_Rb_tree<long, std::pair<const long, CBlendedParticleEffectSet>, ..>::_M_erase(_Rb_tree_node*) -- the tree of map<long, CBlendedParticleEffectSet> frees a subtree: right part by recursion, then the node, then on to the left
// Leaf: ?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@U?$_Select1st@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00450747.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#include "stlport/fable_map.h"
#include "engine/CBlendedParticleEffectSet.h"
#pragma optimize("s", on)
template void std::_Rb_tree<long, std::pair<long const, CBlendedParticleEffectSet>, std::_Select1st<std::pair<long const, CBlendedParticleEffectSet> >, std::less<long>, std::allocator<std::pair<long const, CBlendedParticleEffectSet> > >::_M_erase(std::_Rb_tree_node<std::pair<long const, CBlendedParticleEffectSet> > *);
