// std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, pair<const EOnlineScoreboardActivity, float>, ...>::_M_erase(node*) -- STLport 4.6 _tree.c:
//   the recursive node free of map<EOnlineScoreboardActivity, float> (recurse right, remember left, trivial value, free the node 0x00BFEA14, continue left)
// Leaf: ?_M_erase@?$_Rb_tree@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00566110; called by ~CTCHeroOnlineScoreboard 0x00562FF0, the tree's clear/erase 0x00566BA0 and the pair 0x00567740 / 0x00567EF0.
// Identity (LF16): the map<EOnlineScoreboardActivity, float> tree, fixed by (1) Ego_r.pdb CTCHeroOnlineScoreboard holds that map at +0x20 (its destructor
//   0x00562FF0 calls this body); (2) the pair of destructors that call it: 0x00567740 directly follows ??0?$_Rb_tree<EOnlineScoreboardActivity, pair<.., float>..>
//   0x00567700 (agree_std) and 0x00567EF0 directly follows ??0?$map<EOnlineScoreboardActivity, float> 0x00567EB0 (agree_pdb; its ~map is in FableWin.pdb).
//   STLport member name _M_erase; no PDB name set holds this instance's name (descriptive_names line). The body shape is shared by every trivially
//   destructible tree (no ICF in retail), so the type rests on the callers, not the bytes.
// Was the stand-in ?FreeTree_CTreeOwner_00566110@CTreeOwner_00566110@@QAEXPAUSNode@@@Z over a local node model.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CTCHeroOnlineScoreboard.h"

template void std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, float>, std::_Select1st<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, float> >, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, float> > >::_M_erase(std::_Rb_tree_node<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, float> >*);
