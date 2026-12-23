// CTCVillage::IncreaseHeroEnemyOfGuardsUntil(long frames) -- the hero stays an enemy of the guards until max(now, the present end) + frames
// Leaf: ?IncreaseHeroEnemyOfGuardsUntil@CTCVillage@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006588DC, 47 bytes, `ret 4`; a size-optimised TU. Callees: CTCBase::GetWorld 0x00686A70, CWorld::GetFrame 0x0049D870.
// Name: Ego_r.pdb and FableWin.pdb. HeroEnemyOfGuardsUntil is at +0xD4. The maximum is a function that returns a reference: retail selects a pointer to the member or to
//   the stack copy of the present frame.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCVILLAGE_INCREASEHEROENEMYOFGUARDS
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_VILLAGE_ADD_TORCH_PASS33
#define FABLE_RETAIL_CWORLD
#include "engine/CWorld.h"
#include "engine/CTCVillage.h"
#include "engine/CThing.h"
#include "engine/CTCVillageMember.h"

template<class T> inline const T& MaxOf(const T& a, const T& b) { return (a < b) ? b : a; }

void CTCVillage::IncreaseHeroEnemyOfGuardsUntil(long frames)
{
    long now = GetWorld().GetFrame();
    HeroEnemyOfGuardsUntil = MaxOf(now, HeroEnemyOfGuardsUntil) + frames;
}
