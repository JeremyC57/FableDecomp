// CTCActivationReceptorRelay::SetSelfTriggeringIfTriggerPresent() -- false: a relay never triggers itself
// Leaf: ?SetSelfTriggeringIfTriggerPresent@CTCActivationReceptorRelay@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE6B3, thiscall.
// Identity: slot 30 of the class's retail RTTI vftable 0x012414EC; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
// Size mode: 0x004DE6B3 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "engine/CTCActivationReceptorRelay.h"

bool CTCActivationReceptorRelay::SetSelfTriggeringIfTriggerPresent()
{
    return false;
}
