// std::_Rb_tree<EHeroAbility, pair<const EHeroAbility, NUISystem::CComponent*>, _Select1st<..>, less<EHeroAbility>, allocator<..> >::~_Rb_tree()
//   -- clear every node (out-of-line _Rb_tree::clear 0x00579353), then free the header node (_Rb_tree_base::~_Rb_tree_base, the null-tested
//   free): the destructor of the map<EHeroAbility, NUISystem::CComponent*> members (CTCInventoryAbilities UnassignedIcons +0x1A0 /
//   AbilitiesMenuEntries +0x1AC, ~CTCInventoryAbilities 0x005F3CFE; CTCInventoryExperience UpgradableAbilities +0x230, ~CTCInventoryExperience 0x0057846F).
// Leaf: ??1?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579616, 23 bytes: `push esi ; mov esi,ecx ; call 0x00579353 ; mov esi,[esi] ; test esi,esi ; je ;
//   push esi ; call free ; pop ecx` (size-optimised TU).
// Respell (agent DEF39, 2026-12-07, T3 nf399 / the 0x005F3CFE dtor): the 0x005796AB / 0x00579FAA recipe on stlport/fable_map.h (clear declared
//   only, FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE); was the descriptive stand-in std::list_T_00579616::~list_T_00579616. The spelling is the one
//   the landed ~CTCInventoryExperience 0x0057846F already binds here (by template structure; both PDBs are Dinkumware builds); the clear() it
//   calls is the spelling the landed 0x005F1B10 binds at 0x00579353.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "stlport/fable_map.h"
#include "engine/EHeroAbility.h"
namespace NUISystem { class CComponent; }
namespace std {
template _Rb_tree<EHeroAbility, pair<EHeroAbility const, NUISystem::CComponent*>, _Select1st<pair<EHeroAbility const, NUISystem::CComponent*> >, less<EHeroAbility>, allocator<pair<EHeroAbility const, NUISystem::CComponent*> > >::~_Rb_tree();
} // namespace std
