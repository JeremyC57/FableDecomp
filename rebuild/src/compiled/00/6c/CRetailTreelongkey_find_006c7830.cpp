// std::map<long, COpinionDeed*>'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C7830, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is CTCHeroOpinionDeedLog::OpinionDeedMap (+0xC in Ego_r.pdb and FableWin.pdb);
//   (2) retail caller(s): CTCHeroOpinionDeedLog::GetDeedFromHandle 0x006C58F0 [QBE] (`lea esi,[ecx+0Ch]`), InformRelevantThingsOfDeed 0x006C6040 and 0x006C7CA0 (one address, so the const instance);
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@J@?$_Rb_tree@JU?$pair@$$CBJPAVCOpinionDeed@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCOpinionDeed@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCOpinionDeed@@@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBJPAVCOpinionDeed@@@std@@U?$_Const_traits@U?$pair@$$CBJPAVCOpinionDeed@@@std@@@2@@1@ABJ@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
class COpinionDeed;

typedef std::_Rb_tree<long, std::pair<const long, COpinionDeed* >, std::_Select1st<std::pair<const long, COpinionDeed* > >, std::less<long>, std::allocator<std::pair<const long, COpinionDeed* > > > CTree_006c7830;
template CTree_006c7830::const_iterator CTree_006c7830::find<long>(const long&) const;
