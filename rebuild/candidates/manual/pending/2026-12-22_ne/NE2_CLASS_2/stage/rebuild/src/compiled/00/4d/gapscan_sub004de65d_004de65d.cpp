// CTCActivationReceptorCreatureGenerator::SetSelfTriggeringIfTriggerPresent() -- false: a creature generator never triggers itself
// Leaf: ?SetSelfTriggeringIfTriggerPresent@CTCActivationReceptorCreatureGenerator@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE65D, thiscall.
// Identity: slot 30 of the class's retail RTTI vftable 0x012413EC; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
#include "engine/CTCActivationReceptorCreatureGenerator.h"

bool CTCActivationReceptorCreatureGenerator::SetSelfTriggeringIfTriggerPresent()
{
    return false;
}
