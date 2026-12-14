// std::map<EQuakeStrength, float>'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F1FA0, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is CRumbleDef::QuakeIntensities (+0x28 in Ego_r.pdb and FableWin.pdb);
//   (2) retail caller(s): CTCDRumble::Create 0x007F1B70 (`lea edi,[esi+28h]` on its const CRumbleDef);
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@W4EQuakeStrength@@@?$_Rb_tree@W4EQuakeStrength@@U?$pair@$$CBW4EQuakeStrength@@M@std@@U?$_Select1st@U?$pair@$$CBW4EQuakeStrength@@M@std@@@3@U?$less@W4EQuakeStrength@@@3@V?$allocator@U?$pair@$$CBW4EQuakeStrength@@M@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EQuakeStrength@@M@std@@U?$_Const_traits@U?$pair@$$CBW4EQuakeStrength@@M@std@@@2@@1@ABW4EQuakeStrength@@@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#include "engine/NCreatureActionEvents.h"

typedef std::_Rb_tree<EQuakeStrength, std::pair<const EQuakeStrength, float >, std::_Select1st<std::pair<const EQuakeStrength, float > >, std::less<EQuakeStrength>, std::allocator<std::pair<const EQuakeStrength, float > > > CTree_007f1fa0;
template CTree_007f1fa0::const_iterator CTree_007f1fa0::find<EQuakeStrength>(const EQuakeStrength&) const;
