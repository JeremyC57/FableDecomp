// std map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::vector<std::pair<float, CWideString> >> tree -- STLport 4.6 _map.h operator[]
// Leaf: ??A?$map@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@4@@std@@QAEAAV?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@1@ABW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056A680.
// Identity: callers 0x00563480 and 0x00563920 (landed, bind this name)
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#include "engine/CTCHeroOnlineScoreboard.h"
template std::vector<std::pair<float, CWideString> >& std::map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::vector<std::pair<float, CWideString> > >::operator[](CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const&);
