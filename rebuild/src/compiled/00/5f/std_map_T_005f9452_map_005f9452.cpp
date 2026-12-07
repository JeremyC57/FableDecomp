// std::map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>::map() -- STLport 4.6 _map.h no-argument constructor (FABLE_RETAIL_STLP_MAP):
//   `_M_t(_Compare(), allocator_type())`, the two empty temporaries passed to the out-of-line _Rb_tree(comp, alloc) 0x005F8FBC
// Leaf: ??0?$map@W4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@std@@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@6@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9452, 25 bytes (size TU; frame: the reused [ebp-1] temporary slot).
// Identity: FableWin.pdb (one PDB) spelling of the CategoriesLists map constructor (Ego_r.pdb CTCInventoryAbilities member types: CTCInventoryAbilities::EUISpellCategory keys,
//   NUISystem::CComponent* values); called from CTCInventoryAbilities::CTCInventoryAbilities 0x005F3BCF.
// Port (agent DEF36, ruling R35-3): was the made-up ?map@map_T_005f9452@std@@QAEPAU12@XZ (a by-value method over two char temporaries); now stlport/fable_map.h,
//   explicit instantiation (precedent 0x0042BF35).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/CTCInventoryAbilities.h"
template std::map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>::map();
