// CAmbientTriggerVolumeVisitor::Visit(CAmbientTrigger*) -- calls CAmbientTrigger::UpdateVolume with the source that sent the visitor
// Leaf: ?Visit@CAmbientTriggerVolumeVisitor@@UAEXPAVCAmbientTrigger@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46F80, 16 bytes, thiscall `ret 4`.
// Retail bytes:  mov eax, dword ptr [ecx + 4] ; mov ecx, dword ptr [esp + 4] ; push eax ; call 0xc624c0 ; ret 4
// Identity: slot 0 of the vtable 0x012B7E60; CAmbientSource::Finish 0x00C472B0 builds the visitor with itself and hands it to its list. Callee: CAmbientTrigger::UpdateVolume 0x00C624C0.
//   libpk has no PDB or RTTI; the class name is descriptive.
#include "libpk/CAmbientTrigger.h"
#include "libpk/CAmbientVisitors.h"

void CAmbientTriggerVolumeVisitor::Visit(CAmbientTrigger* trigger)
{
    trigger->UpdateVolume(m_pSource);
}
