// std::map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, float>'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, non-const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x00566F50, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is CTCHeroOnlineScoreboard::LocalScoreboard (Ego_r.pdb +0x20, FableWin.pdb +0x24; retail +0x1C, engine/CTCHeroOnlineScoreboard.h);
//   (2) retail caller(s): CTCHeroOnlineScoreboard::UpdateScoreForActivity 0x0055F3B0 [QAE] (`lea esi,[ecx+1Ch]`);
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the non-const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@?$_Rb_tree@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@2@@1@ABW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "stlport/fable_map.h"
#include "engine/CTCHeroOnlineScoreboard.h"

typedef std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<const CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, float >, std::_Select1st<std::pair<const CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, float > >, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<std::pair<const CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, float > > > CTree_00566f50;
template CTree_00566f50::iterator CTree_00566f50::find<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>(const CTCHeroOnlineScoreboard::EOnlineScoreboardActivity&);
