// std::_Construct<T, T>(T*, const T&), T = CTCHeroOnlineScoreboard::CActivity -- STLport 4.6 _construct.h: null-tested placement copy of a scoreboard activity: three strings, decimal places, lower-is-better flag
// Leaf: ??$_Construct@VCActivity@CTCHeroOnlineScoreboard@@V12@@std@@YIXPAVCActivity@CTCHeroOnlineScoreboard@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00565780, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_fill_n of the same class (0x005657C0).
// Name: no PDB lists this instance; spelled <T, T> as every landed _Construct row (STLport).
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
typedef CTCHeroOnlineScoreboard::CActivity Value;
template void __fastcall std::_Construct(Value*, const Value&);
