// LHA::CEventPlayOptions::SetInterruptable(bool interruptable) -- store Params.Interruptable and set its bit 0x80 in WhichParams
// Leaf: ?SetInterruptable@CEventPlayOptions@LHA@@QAEX_N@Z
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0A880, thiscall, `ret 4`: `or byte ptr [ecx+26h],80h`, then the store at +0x54.
// Name: descriptive (no PDB holds a method name of LHA); class and members are of Ego_r.pdb. Was CAnimateThing::SetAsFinished, a propagated label.
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_PARAMSETTERS
#include "engine/LHA_CEventPlayOptions.h"

void LHA::CEventPlayOptions::SetInterruptable(bool interruptable)
{
    WhichParams |= 0x80;
    Params.Interruptable = interruptable;
}
