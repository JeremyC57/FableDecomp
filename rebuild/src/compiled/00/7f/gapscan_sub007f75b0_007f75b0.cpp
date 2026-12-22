// CTCActivationReceptorCreatureGenerator::Deactivate() -- the base version
// Leaf: ?Deactivate@CTCActivationReceptorCreatureGenerator@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F75B0, thiscall.
// Identity: slot 29 of the class's retail RTTI vftable 0x012413EC; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
// Callee: CTCActivationReceptorBase::Deactivate 0x007F7700 (tail jump).
#include "engine/CTCActivationReceptorCreatureGenerator.h"

void CTCActivationReceptorCreatureGenerator::Deactivate()
{
    CTCActivationReceptorBase::Deactivate();
}
