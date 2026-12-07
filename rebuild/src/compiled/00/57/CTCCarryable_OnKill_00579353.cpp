// std::_Rb_tree<EHeroAbility, pair<const EHeroAbility, NUISystem::CComponent*>, ...>::clear() -- (map<EHeroAbility, NUISystem::CComponent*>)
//   STLport 4.6 _tree.h clear: when the tree has nodes, erase them from the root, reset the header's leftmost / root / rightmost, zero the count
// Leaf: ?clear@?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579353, 41 bytes, thiscall (this in esi from ecx), plain `ret`; size-optimised TU.
// Identity (agent DEF40, 2026-12-07; DEF39 NAME_FIXES): called by the tree destructor 0x00579616 (landed ~_Rb_tree<EHeroAbility, ...>; a tree
//   destructor calls the tree's own clear, STLport `~_Rb_tree() { clear(); }`) and by CTCInventoryAbilities 0x005EEFF2 / 0x005F1B10, whose
//   landed objects already bind this exact spelling here (table witness 0x005F1B10). The body calls _M_erase 0x00578FA1 (respelt in this run)
//   on the root. The spelling is the one the repo STLport emits (by template structure; in no PDB name set).
// DEF40: was the made-up free __fastcall ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z (catalog RbTree_Clear, manifest CTCCarryable::OnKill,
//   propagated). Model: the landed 0x005793E8 form (fable_map.h body; _M_erase declared only, FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EHeroAbility.h"
namespace NUISystem { class CComponent; }
namespace std {
template void _Rb_tree<EHeroAbility, pair<EHeroAbility const, NUISystem::CComponent*>, _Select1st<pair<EHeroAbility const, NUISystem::CComponent*> >, less<EHeroAbility>, allocator<pair<EHeroAbility const, NUISystem::CComponent*> > >::clear();
}
