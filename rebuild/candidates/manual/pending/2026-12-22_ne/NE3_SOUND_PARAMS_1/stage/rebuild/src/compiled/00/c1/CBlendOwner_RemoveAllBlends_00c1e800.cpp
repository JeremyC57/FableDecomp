// CDriverGroup::RemoveAllDrivers() -- empties both driver lists by removing each list's last entry through RemoveDriver until its count is zero
// Leaf: ?RemoveAllDrivers@CDriverGroup@@QAEXXZ
// Naming (NE3, 2026-12-22): was CBlendOwner::RemoveAllBlends(). The object is the sound bank's numbered driver group (libpk/CDriverGroup.h).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E800, 72 bytes (`ret`). Caller: the destructor 0x00C1E850.
// Callees: RemoveDriver 0x00C1E7D0 (thiscall, one driver).
// Shape: two rotated `while (count)` loops; the last entry is `data[count - 1]` (`mov edx,[ecx+eax*4-4]`), the count
//   re-read after every call.
#include "libpk/CDriverGroup.h"

void CDriverGroup::RemoveAllDrivers()
{
    while (m_loopingDrivers.m_count)
        RemoveDriver(reinterpret_cast<CDriver*>(m_loopingDrivers.m_data[m_loopingDrivers.m_count - 1]));
    while (m_otherDrivers.m_count)
        RemoveDriver(reinterpret_cast<CDriver*>(m_otherDrivers.m_data[m_otherDrivers.m_count - 1]));
}
