// CTCActivationReceptorCreatureGenerator::SetSelfTriggeringIfTriggerPresent() -- false: a creature generator never triggers itself
// Leaf: ?SetSelfTriggeringIfTriggerPresent@CTCActivationReceptorCreatureGenerator@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE65D, thiscall.
// Identity: slot 30 of the class's retail RTTI vftable 0x012413EC; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
// Size mode: 0x004DE65D is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "engine/CTCActivationReceptorCreatureGenerator.h"

bool CTCActivationReceptorCreatureGenerator::SetSelfTriggeringIfTriggerPresent()
{
    return false;
}
