// __thiscall std::map<enum CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, class std::vector<struct std::pair<float, class CWideString>, class std::allocator<struct std::pair<float, class CWideString>>>, struct std::less<enum CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, class std::allocator<struct std::pair<enum CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, class std::vector<struct std::pair<float, class CWideString>, class std::allocator<struct std::pair<float, class CWideString>>>>>>::~map<enum CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, class std::vector<struct std::pair<float, class CWideString>, class std::allocator<struct std::pair<float, class CWideString>>>, struct std::less<enum CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, class std::allocator<struct std::pair<enum CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, class std::vector<struct std::pair<float, class CWideString>, class std::allocator<struct std::pair<float, class CWideString>>>>>>(void)
// Leaf: ??1?$map@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056A5C0
// Name: the landed insert_unique 0056a370 of this tree lies between its rows; ~CTCHeroOnlineScoreboard calls it.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00569A80 + pair order. Was ??1CRetailTree_erase00569a80@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00569A80 has its own row.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CTCBase.h"
#include "engine/CTCHeroOnlineScoreboard.h"

template std::map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::vector<std::pair<float, CWideString >, std::allocator<std::pair<float, CWideString > > >, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity >, std::allocator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString >, std::allocator<std::pair<float, CWideString > > > > > >::~map();
