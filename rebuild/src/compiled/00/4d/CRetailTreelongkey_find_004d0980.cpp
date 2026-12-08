// std::map<long, CCharString>'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D0980, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is CGlobalDef::ConversationCameras (Ego_r.pdb +0xF8, FableWin.pdb +0x10C; retail +0xF4 with 12-byte STLport maps);
//   (2) retail caller(s): CSubtitledMessage::AddCameraTagFromIndex 0x004CE4E0 (`lea edi,[esi+0F4h]` on its CDefPointer<const CGlobalDef>);
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@J@?$_Rb_tree@JU?$pair@$$CBJVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBJVCCharString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCCharString@@@std@@U?$_Const_traits@U?$pair@$$CBJVCCharString@@@std@@@2@@1@ABJ@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#include "fable_string.h"

typedef std::_Rb_tree<long, std::pair<const long, CCharString >, std::_Select1st<std::pair<const long, CCharString > >, std::less<long>, std::allocator<std::pair<const long, CCharString > > > CTree_004d0980;
template CTree_004d0980::const_iterator CTree_004d0980::find<long>(const long&) const;
