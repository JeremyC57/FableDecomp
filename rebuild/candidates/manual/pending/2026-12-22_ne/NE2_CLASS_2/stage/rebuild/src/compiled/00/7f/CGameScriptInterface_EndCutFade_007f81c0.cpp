// CTCActivationReceptorRelay::Activate() -- the base version, then the relay's own trigger on
// Leaf: ?Activate@CTCActivationReceptorRelay@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F81C0, thiscall.
// Identity: slot 28 of the class's retail RTTI vftable 0x012414EC; the class tables of Ego_r.pdb and FableWin.pdb agree. Was the made-up
//   FableEndCut_007f81c0::EndCutFade.
// Callees: CTCActivationReceptorBase::Activate 0x007F76E0, CTCActivationReceptorRelay::SetTriggerState 0x007F8160.
#include "engine/CTCActivationReceptorRelay.h"

void CTCActivationReceptorRelay::Activate()
{
    CTCActivationReceptorBase::Activate();
    SetTriggerState(true);
}
