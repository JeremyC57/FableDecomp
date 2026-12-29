// LHA::CEventPlayOptions::SetLoopCount(int loopCount) -- store Params.LoopCount and set its bit 0x20 in WhichParams
// Leaf: ?SetLoopCount@CEventPlayOptions@LHA@@QAEXH@Z
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0A860, thiscall, `ret 4`: `or byte ptr [ecx+26h],20h`, then the store at +0x48.
// Name: descriptive (no PDB holds a method name of LHA); class and members are of Ego_r.pdb. Was CAnimateThing::SetAsFinished, a propagated label.
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_PARAMSETTERS
#include "engine/LHA_CEventPlayOptions.h"

void LHA::CEventPlayOptions::SetLoopCount(int loopCount)
{
    WhichParams |= 0x20;
    Params.LoopCount = loopCount;
}
