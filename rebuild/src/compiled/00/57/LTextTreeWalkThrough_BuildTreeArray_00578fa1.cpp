// std::_Rb_tree<EHeroAbility, pair<const EHeroAbility, NUISystem::CComponent*>, _Select1st<..>, less<EHeroAbility>, allocator<..> >::_M_erase(x)
//   -- STLport 4.6 _tree.c: erase the subtree under x without rebalancing (recurse right, walk left, free each node) (map<EHeroAbility, NUISystem::CComponent*>)
// Leaf: ?_M_erase@?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00578FA1, 45 bytes, thiscall (node on the stack, `ret 4`); size-optimised TU.
// Identity (agent DEF40, 2026-12-07): referenced only by its own recursion (call 0x00578FB3) and by the call at 0x00579361 in 0x00579353, the
//   clear() of the same tree (respelt in this run; the landed 0x005F1B10 binds that clear spelling there), whose callers are the tree
//   destructor 0x00579616 (landed ~_Rb_tree<EHeroAbility, ...>) and CTCInventoryAbilities 0x005EEFF2 / 0x005F1B10. STLport 4.6 declares
//   _M_erase private (AAE). The spelling is the one the repo STLport emits (by template structure; in no PDB name set).
// DEF40: was the made-up free __fastcall ?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z (catalog
//   LTextTreeWalkThrough::BuildTreeArray, a label propagated across the 45-byte family). Model: explicit instantiation of the
//   stlport/fable_map.h member (the landed 0x00578FF5 form).
#pragma optimize("s", on)
#include "stlport/fable_map.h"
#include "engine/EHeroAbility.h"
namespace NUISystem { class CComponent; }
namespace std {
template void _Rb_tree<EHeroAbility, pair<EHeroAbility const, NUISystem::CComponent*>, _Select1st<pair<EHeroAbility const, NUISystem::CComponent*> >, less<EHeroAbility>, allocator<pair<EHeroAbility const, NUISystem::CComponent*> > >::_M_erase(_Rb_tree_node<pair<EHeroAbility const, NUISystem::CComponent*> >*);
}
