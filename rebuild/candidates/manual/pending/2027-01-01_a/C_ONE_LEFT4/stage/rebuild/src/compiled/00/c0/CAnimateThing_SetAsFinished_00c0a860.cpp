// LHA::CEventPlayOptions::OverrideLoopCount(int loopCount) -- store Params.LoopCount and set its bit 0x20 in WhichParams
// Leaf: ?OverrideLoopCount@CEventPlayOptions@LHA@@QAEXH@Z
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0A860, thiscall, `ret 4`: `or byte ptr [ecx+26h],20h`, then the store at +0x48.
// Name (proven): the method list of LHA::CEventPlayOptions in the type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb; its order is the order of the functions
//   here (0x00C0A800..0x00C0A8C0), and parameter types, bits and members agree. No PDB has a symbol for it.
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_PARAMSETTERS
#include "engine/LHA_CEventPlayOptions.h"

void LHA::CEventPlayOptions::OverrideLoopCount(int loopCount)
{
    WhichParams |= 0x20;
    Params.LoopCount = loopCount;
}
