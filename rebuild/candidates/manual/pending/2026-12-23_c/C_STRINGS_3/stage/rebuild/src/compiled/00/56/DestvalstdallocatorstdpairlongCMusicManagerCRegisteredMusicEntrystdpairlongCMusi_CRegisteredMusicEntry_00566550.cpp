// std::_Destroy<CTCHeroOnlineScoreboard::CClanMember>(CTCHeroOnlineScoreboard::CClanMember*) -- destroy a clan member in place (STLport stl/_construct.h)
// Leaf: ??$_Destroy@VCClanMember@CTCHeroOnlineScoreboard@@@std@@YIXPAVCClanMember@CTCHeroOnlineScoreboard@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00566550; no vftable store.
// Name: third of the chain ~T 0x00564890, ??_G 0x005658A0; 0x00566530 beside it is _Destroy<CClanInfo>.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CTCHeroOnlineScoreboard.h"

template void __fastcall std::_Destroy<CTCHeroOnlineScoreboard::CClanMember >(CTCHeroOnlineScoreboard::CClanMember*);
