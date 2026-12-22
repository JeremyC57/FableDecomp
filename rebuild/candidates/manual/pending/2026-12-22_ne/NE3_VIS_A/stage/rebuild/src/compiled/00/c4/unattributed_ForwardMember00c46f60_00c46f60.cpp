// CAmbientChannelUpdateVisitor::Visit(CAmbientChannel*) -- calls CAmbientChannel::Update with the source that sent the visitor
// Leaf: ?Visit@CAmbientChannelUpdateVisitor@@UAEXPAVCAmbientChannel@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46F60, 16 bytes, thiscall `ret 4`.
// Retail bytes:  mov eax, dword ptr [ecx + 4] ; mov ecx, dword ptr [esp + 4] ; push eax ; call 0xc621b0 ; ret 4
// Identity: slot 0 of the vtable 0x012B7E50; CAmbientSource::UpdateChannels 0x00C47210 builds the visitor with itself and hands it to its list. Callee: CAmbientChannel::Update 0x00C621B0.
//   libpk has no PDB or RTTI; the class name is descriptive.
#include "libpk/CAmbientTrigger.h"
#include "libpk/CAmbientVisitors.h"

void CAmbientChannelUpdateVisitor::Visit(CAmbientChannel* channel)
{
    channel->Update(m_pSource);
}
