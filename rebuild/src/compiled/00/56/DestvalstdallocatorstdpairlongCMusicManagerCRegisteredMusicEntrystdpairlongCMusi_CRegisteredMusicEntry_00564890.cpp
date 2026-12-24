// CTCHeroOnlineScoreboard::CClanMember::~CClanMember() -- the compiler-generated destructor: destroys the description, then the name
// Leaf: ??1CClanMember@CTCHeroOnlineScoreboard@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00564890; no vftable store.
// Name: chain ~T 0x00564890, ??_G 0x005658A0, std::_Destroy 0x00566550 of list<CClanMember> ClanMembers.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00A44610.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "engine/CTCHeroOnlineScoreboard.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
typedef CTCHeroOnlineScoreboard::CClanMember TDestroyed;
void EmitDestructor_00564890(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
