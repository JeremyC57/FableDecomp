// CTCActivationReceptorRelay::Deactivate() -- the base version, then the relay's own trigger off
// Leaf: ?Deactivate@CTCActivationReceptorRelay@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F81E0, thiscall.
// Identity: slot 29 of the class's retail RTTI vftable 0x012414EC; the class tables of Ego_r.pdb and FableWin.pdb agree. Was the made-up
//   CTCInterface::EndCutFade.
// Callees: CTCActivationReceptorBase::Deactivate 0x007F7700, CTCActivationReceptorRelay::SetTriggerState 0x007F8160.
#include "engine/CTCActivationReceptorRelay.h"

void CTCActivationReceptorRelay::Deactivate()
{
    CTCActivationReceptorBase::Deactivate();
    SetTriggerState(false);
}
