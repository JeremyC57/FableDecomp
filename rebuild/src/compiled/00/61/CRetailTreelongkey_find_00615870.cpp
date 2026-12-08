// std::map<long, CRegion>'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, non-const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x00615870, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is CTCInventoryMap::MapRegions (Ego_r.pdb +0x270, FableWin.pdb +0x2C0; retail +0x218, engine/CTCInventoryMap.h);
//   (2) retail caller(s): CTCInventoryMap::SetPanMode 0x005FB8F0 [QAE] (`lea edi,[esi+218h]`);
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the non-const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@J@?$_Rb_tree@JU?$pair@$$CBJVCRegion@@@std@@U?$_Select1st@U?$pair@$$CBJVCRegion@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCRegion@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCRegion@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCRegion@@@std@@@2@@1@ABJ@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "stlport/fable_map.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CREGION
#include "engine/CRegion.h"

typedef std::_Rb_tree<long, std::pair<const long, CRegion >, std::_Select1st<std::pair<const long, CRegion > >, std::less<long>, std::allocator<std::pair<const long, CRegion > > > CTree_00615870;
template CTree_00615870::iterator CTree_00615870::find<long>(const long&);
