// std::map<long, CEngineTextureDecal>'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, non-const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070A860, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is the local texture_to_decal_map of CTCTextureDecal::PeekEngineDecals (S_BPREL32 in Ego_r.pdb and FableWin.pdb, with a non-const _Tree_iterator engine_decal_it);
//   (2) retail caller(s): CTCTextureDecal::PeekEngineDecals 0x0070A570 [QAE];
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the non-const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@J@?$_Rb_tree@JU?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Select1st@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@1@ABJ@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "stlport/fable_map.h"
#include "engine/CEngineTextureDecal.h"

typedef std::_Rb_tree<long, std::pair<const long, CEngineTextureDecal >, std::_Select1st<std::pair<const long, CEngineTextureDecal > >, std::less<long>, std::allocator<std::pair<const long, CEngineTextureDecal > > > CTree_0070a860;
template CTree_0070a860::iterator CTree_0070a860::find<long>(const long&);
