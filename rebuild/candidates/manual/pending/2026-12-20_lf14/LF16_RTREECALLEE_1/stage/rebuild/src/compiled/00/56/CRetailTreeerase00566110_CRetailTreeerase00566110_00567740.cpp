// std::_Rb_tree<EOnlineScoreboardActivity, pair<const EOnlineScoreboardActivity, float>, ...>::~_Rb_tree() -- STLport 4.6 _tree.h destructor: clear() inline
//   (when the tree holds nodes, _M_erase 0x00566110 on the root, then the header reset and the count zeroed), then the header node freed (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00567740, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF16, R-B1-2 form): the tree type is the callee's, map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, float> (see row 0x00566110). Retail holds
//   two bodies over that callee that differ only in their rel32 call displacements, 0x00567740 and 0x00567EF0: the tree's destructor and the map's. Retail
//   links without identical-COMDAT folding (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.
// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name; FableWin.pdb holds the ~map spelling (no address of ours); (b) $MAP has no name at
//   either address; (c) retail neighbours decide: this body directly follows the tree constructor 0x00567700 (agree_std) and 0x00567EF0 directly follows
//   map::map() 0x00567EB0 (agree_pdb): VC7.1 emitted each constructor and destructor together. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00566110@@QAE@XZ over a local node model, shared with 0x00567EF0 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CTCHeroOnlineScoreboard.h"

template std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, float>, std::_Select1st<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, float> >, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, float> > >::~_Rb_tree();
