// std::map<EHeroTrainableStatType, SExpSpendUndo>::map() -- STLport 4.6 _map.h no-argument constructor (FABLE_RETAIL_STLP_MAP): `_M_t(_Compare(), allocator_type())`,
//   the two empty temporaries passed to the out-of-line _Rb_tree(comp, alloc) 0x0057962D
// Leaf: ??0?$map@W4EHeroTrainableStatType@@USExpSpendUndo@@U?$less@W4EHeroTrainableStatType@@@std@@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@USExpSpendUndo@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057A0E8, /Os.
//   Ego_r.pdb member type of CTCInventoryExperience::UndoableStatBuys (+0x140): map<EHeroTrainableStatType, SExpSpendUndo>; the call chain map 0x0057A0E8 -> _Rb_tree 0x0057962D -> _Rb_tree_base 0x005793A0 is
//   the CTCInventoryExperience ctor 0x0057832D's (member order +0x134 / +0x140 / +0x14C / +0x224, `lea ecx,[esi+off] ; call`). Name: FableWin.pdb (one PDB)
//   carries this map() spelling, as for the precedent EHeroAbility / CComponent* chain 0x00579842 / 0x005795EC / 0x0057937C (DEF36 rt).
// Port (agent DEF38, 2026-12-07, scope 4: the 0x0057832D map ctors' stand-in selves first): was the stand-in ?map@map_T_0057a0e8@std@@QAEPAU12@XZ.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#define FABLE_RETAIL_SEXPSPENDUNDO_ONLY
#include "engine/EHeroTrainableStatType.h"
#include "engine/CTCInventoryExperience.h"
template std::map<EHeroTrainableStatType, SExpSpendUndo>::map();
