// CTCActivationReceptorRelay::SetSelfTriggeringIfTriggerPresent() -- false: a relay never triggers itself
// Leaf: ?SetSelfTriggeringIfTriggerPresent@CTCActivationReceptorRelay@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE6B3, thiscall.
// Identity: slot 30 of the class's retail RTTI vftable 0x012414EC; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
#include "engine/CTCActivationReceptorRelay.h"

bool CTCActivationReceptorRelay::SetSelfTriggeringIfTriggerPresent()
{
    return false;
}
