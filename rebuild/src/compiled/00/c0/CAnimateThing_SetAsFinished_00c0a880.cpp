// LHA::CEventPlayOptions::OverrideInterruptable(bool interruptable) -- store Params.Interruptable and set its bit 0x80 in WhichParams
// Leaf: ?OverrideInterruptable@CEventPlayOptions@LHA@@QAEX_N@Z
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0A880, thiscall, `ret 4`: `or byte ptr [ecx+26h],80h`, then the store at +0x54.
// Name (proven): the method list of LHA::CEventPlayOptions in the type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb; its order is the order of the functions
//   here (0x00C0A800..0x00C0A8C0), and parameter types, bits and members agree. No PDB has a symbol for it.
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_PARAMSETTERS
#include "engine/LHA_CEventPlayOptions.h"

void LHA::CEventPlayOptions::OverrideInterruptable(bool interruptable)
{
    WhichParams |= 0x80;
    Params.Interruptable = interruptable;
}
