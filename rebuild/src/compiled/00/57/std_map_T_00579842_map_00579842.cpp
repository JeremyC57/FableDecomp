// std::map<EHeroAbility, NUISystem::CComponent*>::map() -- STLport 4.6 _map.h no-argument constructor (FABLE_RETAIL_STLP_MAP):
//   `_M_t(_Compare(), allocator_type())`, the two empty temporaries passed to the out-of-line _Rb_tree(comp, alloc) 0x005795EC
// Leaf: ??0?$map@W4EHeroAbility@@PAVCComponent@NUISystem@@U?$less@W4EHeroAbility@@@std@@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579842, 25 bytes (size TU; frame: the reused [ebp-1] temporary slot).
// Identity: FableWin.pdb (one PDB) spelling of the UnassignedIcons / AbilitiesMenuEntries map constructor (Ego_r.pdb CTCInventoryAbilities member types: EHeroAbility keys,
//   NUISystem::CComponent* values); called from CTCInventoryAbilities::CTCInventoryAbilities 0x005F3BCF (x2: UnassignedIcons, AbilitiesMenuEntries) and CTCInventoryExperience::CTCInventoryExperience 0x0057832D.
// Port (agent DEF36, ruling R35-3): was the made-up ?map@map_T_00579842@std@@QAEPAU12@XZ (a by-value method over two char temporaries); now stlport/fable_map.h,
//   explicit instantiation (precedent 0x0042BF35).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/EHeroAbility.h"
namespace NUISystem { class CComponent; }
template std::map<EHeroAbility, NUISystem::CComponent*>::map();
