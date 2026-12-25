// CInstance::Final() -- pass a scratch message word through the mailbox queue at +0xc (DispatchMessage 0x00C392F0)
// Leaf: ?Final@CInstance@@QAEXXZ
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?Final@CActivationReceptor_00c38b20@@QAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38B10, 15 bytes, thiscall, plain `ret`.
// Identity: called by the landed receptor destructor 0x00C38B20 (state 5, bound ?Final@CInstance@@QAEXXZ)
//   and by 0x00C390EC; the sibling 0x00C38AF0 (bound ?Stop@...) does the same on the queue at +0xd8. The catalog label
//   "CComponent::GetCurrentState" is propagated. Descriptive (libpk, no PDB/RTTI).
// Callee: CInstanceFinalMailbox::Receive(void*) 0x00C392F0 (the landed symbol).
// Shape: the message is the `push ecx` frame word; its address is the only argument.
#include "libpk/CInstance.h"

void CInstance::Final()
{
    long message;
    m_entry.Receive(&message);
}
