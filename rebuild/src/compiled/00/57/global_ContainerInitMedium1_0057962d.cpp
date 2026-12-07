// std::_Rb_tree<EHeroTrainableStatType, pair<const EHeroTrainableStatType, SExpSpendUndo>, ...>::_Rb_tree(const less&, const allocator&) -- STLport tree constructor: the base
//   constructor allocates the header (0x005793A0), then count 0 and the empty header (_M_empty_initialize)
// Leaf: ??0?$_Rb_tree@W4EHeroTrainableStatType@@U?$pair@$$CBW4EHeroTrainableStatType@@USExpSpendUndo@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroTrainableStatType@@USExpSpendUndo@@@std@@@3@U?$less@W4EHeroTrainableStatType@@@3@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@USExpSpendUndo@@@std@@@3@@std@@QAE@ABU?$less@W4EHeroTrainableStatType@@@1@ABV?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@USExpSpendUndo@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057962D, /Os.
//   Ego_r.pdb member type of CTCInventoryExperience::UndoableStatBuys (+0x140): map<EHeroTrainableStatType, SExpSpendUndo>; the call chain map 0x0057A0E8 -> _Rb_tree 0x0057962D -> _Rb_tree_base 0x005793A0 is
//   the CTCInventoryExperience ctor 0x0057832D's (member order +0x134 / +0x140 / +0x14C / +0x224, `lea ecx,[esi+off] ; call`). The PDBs are Dinkumware builds:
//   the STLport spelling follows by template structure (R35-3; precedent the EHeroAbility / CComponent* chain 0x00579842 / 0x005795EC / 0x0057937C, DEF36 rt).
// Port (agent DEF38, 2026-12-07, scope 4: the 0x0057832D map ctors' stand-in selves first): was the stand-in ?Container_InitMedium1@ListNodeOwner_0057962d@@QAEPAU1@KK@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#define FABLE_RETAIL_SEXPSPENDUNDO_ONLY
#include "engine/EHeroTrainableStatType.h"
#include "engine/CTCInventoryExperience.h"
template std::_Rb_tree<EHeroTrainableStatType, std::pair<const EHeroTrainableStatType, SExpSpendUndo>, std::_Select1st<std::pair<const EHeroTrainableStatType, SExpSpendUndo> >, std::less<EHeroTrainableStatType>, std::allocator<std::pair<const EHeroTrainableStatType, SExpSpendUndo> > >::_Rb_tree(const std::less<EHeroTrainableStatType>&, const std::allocator<std::pair<const EHeroTrainableStatType, SExpSpendUndo> >&);
