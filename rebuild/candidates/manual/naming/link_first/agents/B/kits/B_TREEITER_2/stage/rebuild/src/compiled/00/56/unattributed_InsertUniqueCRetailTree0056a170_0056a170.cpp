// std map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::vector<std::pair<float, CWideString> >> tree -- STLport 4.6 _tree.c insert_unique(const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@4@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@4@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056A170.
// Identity: calls the iterator operator-- 0x005662B0; type as in the row of that iterator
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "engine/CTCHeroOnlineScoreboard.h"
template std::pair<std::_Rb_tree_iterator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString> > >, std::_Nonconst_traits<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString> > > > >, bool> std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString> > >, std::_Select1st<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString> > > >, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity >, std::allocator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString> > > > >::insert_unique(const std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString> > >&);
