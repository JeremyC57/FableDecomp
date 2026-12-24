// std::_Destroy<CTCHeroOnlineScoreboard::CClanInfo>(CTCHeroOnlineScoreboard::CClanInfo*) -- destroy a clan record in place (STLport stl/_construct.h)
// Leaf: ??$_Destroy@VCClanInfo@CTCHeroOnlineScoreboard@@@std@@YIXPAVCClanInfo@CTCHeroOnlineScoreboard@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00566530; no vftable store.
// Name: destroys a CCharString at +0x0C and CWideStrings at +0x08 and +0x00, the members of CClanInfo; beside _Destroy<CClanMember> 0x00566550.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CTCHeroOnlineScoreboard.h"

template void __fastcall std::_Destroy<CTCHeroOnlineScoreboard::CClanInfo >(CTCHeroOnlineScoreboard::CClanInfo*);
