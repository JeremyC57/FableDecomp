// std::_Rb_tree<CTCInventoryAbilities::EUISpellCategory, pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>, ...>::_M_erase(x)
//   -- STLport 4.6 _tree.c: erase the subtree under x without rebalancing (recurse right, walk left, free each node)
//   (map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>)
// Leaf: ?_M_erase@?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@4@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F80F4, 45 bytes, thiscall (node on the stack, `ret 4`); size-optimised TU.
// Identity (agent DEF40, 2026-12-07): referenced only by its own recursion (call 0x005F8106) and by the call at 0x005F889E in 0x005F8890, the
//   clear() of the same tree (respelt in this run; the landed 0x005F1B10 binds that clear spelling there), whose callers are the tree
//   destructor 0x005F8FE6 (landed ~_Rb_tree<CTCInventoryAbilities::EUISpellCategory, ...>) and CTCInventoryAbilities 0x005EEFF2 / 0x005F1B10.
//   STLport 4.6 declares _M_erase private (AAE). The spelling is the one the repo STLport emits (by template structure; in no PDB name set).
// DEF40: was the made-up free __fastcall ?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z. Model: explicit
//   instantiation of the stlport/fable_map.h member (the landed 0x00578FF5 form) with the landed 0x005F8FE6's class header set.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/CTCInventoryAbilities.h"
namespace std {
template void _Rb_tree<CTCInventoryAbilities::EUISpellCategory, pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent*>, _Select1st<pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent*> >, less<CTCInventoryAbilities::EUISpellCategory>, allocator<pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent*> > >::_M_erase(_Rb_tree_node<pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent*> >*);
}
