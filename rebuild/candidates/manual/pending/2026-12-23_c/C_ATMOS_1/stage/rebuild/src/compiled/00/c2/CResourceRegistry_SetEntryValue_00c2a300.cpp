// CResourceRegistry::SetEntryValue(unsigned long, float) -- the gain of the entry with this handle, when there is one
// Leaf: ?SetEntryValue@CResourceRegistry@@QAEXKM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2A300, 31 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Only caller: PKCDeferredBank::SetMapHandleGain 0x00C148C0, which passes the float of LHA::CAtmosSystem::SetMapHandleGain(uint, float). The list is asked through its slot 17.
// Naming (kit C_ATMOS_1, 2026-12-26): the self was ?SetEntryValue@CResourceRegistry@@QAEXKJ@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"

void CResourceRegistry::SetEntryValue(unsigned long handle, float gain)
{
    CResourceWorld* entry = m_byHandle.FindByKey(handle);
    if (entry)
        entry->m_gain = gain;
}
