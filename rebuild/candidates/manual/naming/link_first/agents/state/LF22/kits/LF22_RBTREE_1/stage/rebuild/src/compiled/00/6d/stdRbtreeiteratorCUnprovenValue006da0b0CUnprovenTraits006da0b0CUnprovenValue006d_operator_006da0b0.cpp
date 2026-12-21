// std::_Rb_tree_iterator<pair<EHeroExperienceStatCategory const, float>, _Const_traits<..> >::operator++() -- STLport 4.6 (stlport/fable_map.h), explicit instantiation
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBW4EHeroExperienceStatCategory@@M@std@@U?$_Const_traits@U?$pair@$$CBW4EHeroExperienceStatCategory@@M@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006DA0B0, 142 bytes; MATCH at HEAD of this kit.
// Identity (LF22, LF22_RBTREE_1; best evidence, one source): the retail caller(s) 0x00839940 (CThingGameObject::OnHit) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??E?$_Rb_tree_iterator@UCUnprovenValue_006da0b0@@U?$CUnprovenTraits_006da0b0@UCUnprovenValue_006da0b0@@@@@std@....
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/EHeroExperienceStatCategory.h"

template std::_Rb_tree_iterator<std::pair<EHeroExperienceStatCategory const, float>, std::_Const_traits<std::pair<EHeroExperienceStatCategory const, float> > >& std::_Rb_tree_iterator<std::pair<EHeroExperienceStatCategory const, float>, std::_Const_traits<std::pair<EHeroExperienceStatCategory const, float> > >::operator++(void);
