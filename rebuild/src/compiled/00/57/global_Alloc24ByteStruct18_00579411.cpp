// std::_Rb_tree_base<pair<const EHeroTrainableStatType, NUISystem::CComponent*>, allocator<...> >::_Rb_tree_base(const allocator&) -- STLport tree base constructor: clear the
//   header pointer, then allocate the 24-byte header node (16-byte link + key + value)
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579411, /Os.
//   Ego_r.pdb member type of CTCInventoryExperience::UpgradableStats (+0x224): map<EHeroTrainableStatType, NUISystem::CComponent*>; the call chain map 0x0057986E -> _Rb_tree 0x00579681 -> _Rb_tree_base 0x00579411 is
//   the CTCInventoryExperience ctor 0x0057832D's (member order +0x134 / +0x140 / +0x14C / +0x224, `lea ecx,[esi+off] ; call`). The PDBs are Dinkumware builds:
//   the STLport spelling follows by template structure (R35-3; precedent the EHeroAbility / CComponent* chain 0x00579842 / 0x005795EC / 0x0057937C, DEF36 rt).
// Port (agent DEF38, 2026-12-07, scope 4: the 0x0057832D map ctors' stand-in selves first): was the stand-in ?Alloc_24ByteStruct_18@@YIPAPAXPAPAXPAX1@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/EHeroTrainableStatType.h"
namespace NUISystem { class CComponent; }
template std::_Rb_tree_base<std::pair<const EHeroTrainableStatType, NUISystem::CComponent*>, std::allocator<std::pair<const EHeroTrainableStatType, NUISystem::CComponent*> > >::_Rb_tree_base(const std::allocator<std::pair<const EHeroTrainableStatType, NUISystem::CComponent*> >&);
