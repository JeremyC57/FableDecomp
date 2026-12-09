// CTCLifeTimer::SetLifeTimeInSeconds -- set the thing's remaining life from seconds to world frames (FramesLeft = (long)(ConstantFPS * seconds))
// Leaf: ?SetLifeTimeInSeconds@CTCLifeTimer@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E5950 (`fild [0x01375550] ; fmul [esp+4] ; call _ftol ; mov [esi+0Ch],eax`, ret 4).
// Identity (DEF78, F-DEF77-2): Ego_r.pdb + FableWin.pdb ?SetLifeTimeInSeconds@CTCLifeTimer@@QAEXM@Z (Ego_r 0x007E0D80, the unique Ego_r body
//   of this shape on +0x0C). Caller pairing: the retail call 0x0074E696 sits in CTCContainerRewardHero::CreateNewObject 0x0074E560, the Ego_r
//   caller of 0x007E0D80. Ego_r.pdb members (struct_layouts_egor.tsv, sizeof 20): CTCBase +0x00..0x0B, FramesLeft +0x0C, FadeOutBeforeKill
//   +0x10, PerformOnDie +0x11. Was the propagated label CAIStateGroup_BuyFromSeller::BoughtSomething(float).
// Callees: CMainGameComponent::ConstantFPS 0x01375550 (protected static, through the inline GetConstantFPS), _ftol.
// Model: no engine/CTCLifeTimer.h exists; the class is modelled here on the shared CTCBase (FABLE_RETAIL_CTCBASE) with the Ego_r members.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#include "engine/CMainGameComponent.h"

class CTCLifeTimer : public CTCBase {
public:
    void SetLifeTimeInSeconds(float seconds);
    long FramesLeft;                                                     // +0x0c
    bool FadeOutBeforeKill;                                              // +0x10
    bool PerformOnDie;                                                   // +0x11
};

void CTCLifeTimer::SetLifeTimeInSeconds(float seconds)
{
    FramesLeft = (long)((float)CMainGameComponent::GetConstantFPS() * seconds);
}
