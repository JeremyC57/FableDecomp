// public: void __thiscall std::vector<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::allocator<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>>::clear(void)
// Leaf: ?clear@?$vector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$allocator@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00567AC0, length 41 bytes (+ int3 padding).
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCHeroOnlineScoreboard.h"
#include "stlport/fable_containers.h"

template void std::vector<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>::clear();
