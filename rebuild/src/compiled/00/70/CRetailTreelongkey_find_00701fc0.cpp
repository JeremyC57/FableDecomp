// std::map<EOpinionAttitudeType, float>'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x00701FC0, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is CShopDef::AttitudeBuyPriceMultiplier / AttitudeSellPriceMultiplier and COpinionReactionManagerDef::ToleranceToBeingHit (all this type in Ego_r.pdb and FableWin.pdb);
//   (2) retail caller(s): CTCShop::GetAttitudeBuyPriceMultiplier 0x007735D0 / GetAttitudeSellPriceMultiplier 0x00773790 [QBE] (def +0x64 / +0x74) and COpinionReactionManager::GetToleranceToBeingHit 0x00701940 [QBE] (def +0x6C);
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@W4EOpinionAttitudeType@@@?$_Rb_tree@W4EOpinionAttitudeType@@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@U?$less@W4EOpinionAttitudeType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@U?$_Const_traits@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@2@@1@ABW4EOpinionAttitudeType@@@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"

typedef std::_Rb_tree<EOpinionAttitudeType, std::pair<const EOpinionAttitudeType, float >, std::_Select1st<std::pair<const EOpinionAttitudeType, float > >, std::less<EOpinionAttitudeType>, std::allocator<std::pair<const EOpinionAttitudeType, float > > > CTree_00701fc0;
template CTree_00701fc0::const_iterator CTree_00701fc0::find<EOpinionAttitudeType>(const EOpinionAttitudeType&) const;
