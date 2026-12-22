// CFindResourceByBankVisitor::Visit(CPooledResource* resource) -- remember the visited resource (+4) when its bank pointer (+0x20) equals the searched bank (+8)
// Leaf: ?Visit@CFindResourceByBankVisitor@@UAEXPAVCPooledResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C22D90, 18 bytes, thiscall, `ret 4`.
// Identity: slot 0 of the two-slot vtable 0x012B3840 (slot 1 its scalar deleting destructor 0x00C242B0), sent by CSoundEventSet::FindWithBank 0x00C21F50.
//   libpk has no PDB or RTTI; the class name is descriptive.
// Shape: the compare against the key member, then the plain store of the argument.
#include "libpk/CPooledResource.h"
#include "libpk/CSoundEventSetVisitors.h"

void CFindResourceByBankVisitor::Visit(CPooledResource* resource)
{
    if (resource->m_pBank == m_pBank)
        m_pFound = resource;
}
