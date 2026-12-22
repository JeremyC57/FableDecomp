// CAmbientTriggerPlaceVisitor::Visit(CAmbientTrigger*) -- calls CAmbientTrigger::PlaceAt with the source that sent the visitor
// Leaf: ?Visit@CAmbientTriggerPlaceVisitor@@UAEXPAVCAmbientTrigger@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46F70, 16 bytes, thiscall `ret 4`.
// Retail bytes:  mov eax, dword ptr [ecx + 4] ; mov ecx, dword ptr [esp + 4] ; push eax ; call 0xc62460 ; ret 4
// Identity: slot 0 of the vtable 0x012B7E58; CAmbientSource::UpdateTriggers 0x00C47260 builds the visitor with itself and hands it to its list. Callee: CAmbientTrigger::PlaceAt 0x00C62460.
//   libpk has no PDB or RTTI; the class name is descriptive.
#include "libpk/CAmbientTrigger.h"
#include "libpk/CAmbientVisitors.h"

void CAmbientTriggerPlaceVisitor::Visit(CAmbientTrigger* trigger)
{
    trigger->PlaceAt(m_pSource);
}
