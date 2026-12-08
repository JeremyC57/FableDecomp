// std::map<ETargetingType, float>'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F9830, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is CTargetingDef::TargetingRanges (+0x74 in Ego_r.pdb and FableWin.pdb; engine/CTargetingDef.h);
//   (2) retail caller(s): GetTargetingRange 0x00802890, GetTargetingRangeForTargetType 0x008028D0 (const CTargetingDef&) and CTCTargetingSpirit::OnInitialActivate 0x007F98E0 (`lea ...,[def+74h]`);
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@W4ETargetingType@@@?$_Rb_tree@W4ETargetingType@@U?$pair@$$CBW4ETargetingType@@M@std@@U?$_Select1st@U?$pair@$$CBW4ETargetingType@@M@std@@@3@U?$less@W4ETargetingType@@@3@V?$allocator@U?$pair@$$CBW4ETargetingType@@M@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4ETargetingType@@M@std@@U?$_Const_traits@U?$pair@$$CBW4ETargetingType@@M@std@@@2@@1@ABW4ETargetingType@@@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#include "engine/ETargetingType.h"

typedef std::_Rb_tree<ETargetingType, std::pair<const ETargetingType, float >, std::_Select1st<std::pair<const ETargetingType, float > >, std::less<ETargetingType>, std::allocator<std::pair<const ETargetingType, float > > > CTree_007f9830;
template CTree_007f9830::const_iterator CTree_007f9830::find<ETargetingType>(const ETargetingType&) const;
