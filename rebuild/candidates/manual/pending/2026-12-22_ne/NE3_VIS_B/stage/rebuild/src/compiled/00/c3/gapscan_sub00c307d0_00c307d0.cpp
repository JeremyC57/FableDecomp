// CLoadMessageVisitor::Visit(CLoadMessage* message) -- empty: retail keeps nothing of what it did with the message
// Leaf: ?Visit@CLoadMessageVisitor@@UAEXPAUCLoadMessage@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C307D0, 3 bytes: `ret 4`.
// Identity: slot 0 of the two-slot vtable 0x012B4C28 (slot 1 its scalar deleting destructor 0x00C30A50); CLoadLog::SetSourceName 0x00C308A0 sends the visitor over the
//   log's messages. libpk has no PDB or RTTI; the class name is descriptive. Was the stand-in T::DoNothing_00c307d0.
#include "libpk/CLoadLogVisitor.h"

void CLoadMessageVisitor::Visit(CLoadMessage*)
{
}
