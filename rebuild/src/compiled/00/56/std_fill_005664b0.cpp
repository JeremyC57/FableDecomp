// std::fill<CTCHeroOnlineScoreboard::CActivity*, CTCHeroOnlineScoreboard::CActivity>(first, last, const CActivity& val) -- STLport 4.6: assign val to every element of [first, last)
// Leaf: ??$fill@PAVCActivity@CTCHeroOnlineScoreboard@@V12@@std@@YIXPAVCActivity@CTCHeroOnlineScoreboard@@0ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005664B0, 89 bytes, __fastcall, `ret 4`. Only call site 0x0056963B in vector<CActivity>::_M_fill_insert 0x00569550 (landed).
// Element: 16 bytes, three CCharStrings (operator= 0x0099EFB0, three calls an element) and two bools.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type, as in 0x00569550.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/CTCHeroOnlineScoreboard.h"
typedef CTCHeroOnlineScoreboard::CActivity TElement;
template void __fastcall std::fill<TElement*, TElement>(TElement*, TElement*, const TElement&);
