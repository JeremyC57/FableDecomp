// std::_Rb_tree<...>::clear() of the map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, float> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00566110 on the root
//   (header->parent), then the header's left / parent / right reset (re-read per store) and the count zeroed
// Leaf: ?clear@?$_Rb_tree@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00566BA0, 51 bytes, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (CX1 CX1_RTREECLEAR_1, B_RTREECLEAR_2 form): the tree type is the proven callee's: 0x00566110 is STLport _M_erase of map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, float>
//   (landed LF16_RTREECALLEE_1). This is the only out-of-line clear body over that callee in Fable.exe (exe call xrefs of 0x00566110:
//   the tree's ~_Rb_tree / container destructors, 0x00562FF0 (~CTCHeroOnlineScoreboard), and this row), so it is the tree's own clear (landed precedent 0x004CFF70 /
//   0x004E7720; batch-3 ruling: a lone clear body over a proven callee needs no pair order). Descriptive (one-source:callee-tree; STLport
//   4.6 spelling, no PDB name set holds STL instance names).
// Was the stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z (a __fastcall free function on a local model calling ?Detach_00566110@CTCCarryable),
//   a group-1 collision with the other bodies of this shape.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CTCHeroOnlineScoreboard.h"

template void std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, float>, std::_Select1st<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, float> >, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, float> > >::clear();
