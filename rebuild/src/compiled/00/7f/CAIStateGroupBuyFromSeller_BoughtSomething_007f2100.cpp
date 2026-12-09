// CTCLightningOrb::SetLifeTime -- set the orb's lifetime from seconds to world frames (LifeTime = (long)(ConstantFPS * life_time))
// Leaf: ?SetLifeTime@CTCLightningOrb@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F2100 (`fild [0x01375550] ; fmul [esp+4] ; call _ftol ; mov [esi+24h],eax`, ret 4).
// Identity (DEF78, F-DEF77-2): Ego_r.pdb + FableWin.pdb ?SetLifeTime@CTCLightningOrb@@QAEXM@Z (Ego_r 0x007EB720, the same body on
//   LifeTime +0x24). Caller pairing: the retail call 0x008CB47E sits in CCreatureAction_SummonerLightningOrbOutOf::PerformAction 0x008CB250,
//   the Ego_r caller of 0x007EB720; the other Ego_r body of this shape, CTCDPhysicalObstruction::SetLifeTimeSeconds 0x007F8680, has no
//   such caller. Was the propagated label CAIStateGroup_BuyFromSeller::BoughtSomething(float).
// Callees: CMainGameComponent::ConstantFPS 0x01375550 (protected static, through the inline GetConstantFPS), _ftol.
// Model: engine/CTCLightningOrb.h (declares SetLifeTime(float life_time) public; LifeTime +0x24); engine/CMainGameComponent.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCLightningOrb.h"

void CTCLightningOrb::SetLifeTime(float life_time)
{
    LifeTime = (long)((float)CMainGameComponent::GetConstantFPS() * life_time);
}
