// std::map<long, CCountedPointer<CTexture> >'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, non-const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x00566F00, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is CTCHeroOnlineScoreboard::PictureCache (+0x10 in Ego_r.pdb and FableWin.pdb; engine/CTCHeroOnlineScoreboard.h +0x10);
//   (2) retail caller(s): CTCHeroOnlineScoreboard::GetCachedImage 0x0055FC90 [QAE];
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the non-const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@J@?$_Rb_tree@JU?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@U?$_Select1st@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@@1@ABJ@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class CTexture;

typedef std::_Rb_tree<long, std::pair<const long, CCountedPointer<CTexture> >, std::_Select1st<std::pair<const long, CCountedPointer<CTexture> > >, std::less<long>, std::allocator<std::pair<const long, CCountedPointer<CTexture> > > > CTree_00566f00;
template CTree_00566f00::iterator CTree_00566f00::find<long>(const long&);
