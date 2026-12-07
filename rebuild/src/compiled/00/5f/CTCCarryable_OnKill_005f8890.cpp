// std::_Rb_tree<CTCInventoryAbilities::EUISpellCategory, pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>, ...>::clear()
//   -- (map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>) STLport 4.6 _tree.h clear: when the tree has nodes, erase them from
//   the root, reset the header's leftmost / root / rightmost, zero the count
// Leaf: ?clear@?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@4@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F8890, 41 bytes, thiscall (this in esi from ecx), plain `ret`; size-optimised TU.
// Identity (agent DEF40, 2026-12-07; DEF39 NAME_FIXES): called by the tree destructor 0x005F8FE6 (landed ~_Rb_tree<CTCInventoryAbilities::
//   EUISpellCategory, ...>) and by CTCInventoryAbilities 0x005EEFF2 / 0x005F1B10, whose landed objects already bind this exact spelling here
//   (table witness 0x005F1B10). The body calls _M_erase 0x005F80F4 (respelt in this run) on the root. The spelling is the one the repo STLport
//   emits (by template structure; in no PDB name set).
// DEF40: was the made-up free __fastcall ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z. Model: the landed 0x005793E8 form (fable_map.h body; _M_erase
//   declared only, FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY) with the landed 0x005F8FE6's class header set.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/CTCInventoryAbilities.h"
namespace std {
template void _Rb_tree<CTCInventoryAbilities::EUISpellCategory, pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent*>, _Select1st<pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent*> >, less<CTCInventoryAbilities::EUISpellCategory>, allocator<pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent*> > >::clear();
}
