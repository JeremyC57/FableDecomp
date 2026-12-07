// std::map<EHeroTrainableStatType, NUISystem::CComponent*>::map() -- STLport 4.6 _map.h no-argument constructor (FABLE_RETAIL_STLP_MAP): `_M_t(_Compare(), allocator_type())`,
//   the two empty temporaries passed to the out-of-line _Rb_tree(comp, alloc) 0x00579681
// Leaf: ??0?$map@W4EHeroTrainableStatType@@PAVCComponent@NUISystem@@U?$less@W4EHeroTrainableStatType@@@std@@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057986E, /Os.
//   Ego_r.pdb member type of CTCInventoryExperience::UpgradableStats (+0x224): map<EHeroTrainableStatType, NUISystem::CComponent*>; the call chain map 0x0057986E -> _Rb_tree 0x00579681 -> _Rb_tree_base 0x00579411 is
//   the CTCInventoryExperience ctor 0x0057832D's (member order +0x134 / +0x140 / +0x14C / +0x224, `lea ecx,[esi+off] ; call`). Name: FableWin.pdb (one PDB)
//   carries this map() spelling, as for the precedent EHeroAbility / CComponent* chain 0x00579842 / 0x005795EC / 0x0057937C (DEF36 rt).
// Port (agent DEF38, 2026-12-07, scope 4: the 0x0057832D map ctors' stand-in selves first): was the stand-in ?CopyBackBufferToTexture@CDisplayManager@@QAEPAVCTexture@@XZ.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/EHeroTrainableStatType.h"
namespace NUISystem { class CComponent; }
template std::map<EHeroTrainableStatType, NUISystem::CComponent*>::map();
