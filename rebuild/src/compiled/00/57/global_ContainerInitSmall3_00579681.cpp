// std::_Rb_tree<EHeroTrainableStatType, pair<const EHeroTrainableStatType, NUISystem::CComponent*>, ...>::_Rb_tree(const less&, const allocator&) -- STLport tree constructor: the base
//   constructor allocates the header (0x00579411), then count 0 and the empty header (_M_empty_initialize)
// Leaf: ??0?$_Rb_tree@W4EHeroTrainableStatType@@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroTrainableStatType@@@3@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAE@ABU?$less@W4EHeroTrainableStatType@@@1@ABV?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579681, /Os.
//   Ego_r.pdb member type of CTCInventoryExperience::UpgradableStats (+0x224): map<EHeroTrainableStatType, NUISystem::CComponent*>; the call chain map 0x0057986E -> _Rb_tree 0x00579681 -> _Rb_tree_base 0x00579411 is
//   the CTCInventoryExperience ctor 0x0057832D's (member order +0x134 / +0x140 / +0x14C / +0x224, `lea ecx,[esi+off] ; call`). The PDBs are Dinkumware builds:
//   the STLport spelling follows by template structure (R35-3; precedent the EHeroAbility / CComponent* chain 0x00579842 / 0x005795EC / 0x0057937C, DEF36 rt).
// Port (agent DEF38, 2026-12-07, scope 4: the 0x0057832D map ctors' stand-in selves first): was the stand-in ?Container_InitSmall3@ListNodeOwner_00579681@@QAEPAU1@KK@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/EHeroTrainableStatType.h"
namespace NUISystem { class CComponent; }
template std::_Rb_tree<EHeroTrainableStatType, std::pair<const EHeroTrainableStatType, NUISystem::CComponent*>, std::_Select1st<std::pair<const EHeroTrainableStatType, NUISystem::CComponent*> >, std::less<EHeroTrainableStatType>, std::allocator<std::pair<const EHeroTrainableStatType, NUISystem::CComponent*> > >::_Rb_tree(const std::less<EHeroTrainableStatType>&, const std::allocator<std::pair<const EHeroTrainableStatType, NUISystem::CComponent*> >&);
