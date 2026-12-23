// std::_Construct<T, T>(T*, const T&), T = CTCHeroOnlineScoreboard::CClanInfo -- STLport 4.6 _construct.h: null-tested placement copy of a clan record: wide name, id, wide description, home-page string, member count
// Leaf: ??$_Construct@VCClanInfo@CTCHeroOnlineScoreboard@@V12@@std@@YIXPAVCClanInfo@CTCHeroOnlineScoreboard@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00566180, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by the CClanMember construct 0x005661C0.
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/CTCHeroOnlineScoreboard.h"
#include "stlport/fable_containers.h"
typedef CTCHeroOnlineScoreboard::CClanInfo Value;
template void __fastcall std::_Construct(Value*, const Value&);
