// PKCDeferredBank::SetMapHandleGain(unsigned int, float) -- under the library's lock, the gain of one map entry
// Leaf: ?SetMapHandleGain@PKCDeferredBank@@UAEXIM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C148C0, 102 bytes.
// Identity: slot 4 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
// Naming (kit C_ATMOS_1, 2026-12-26): the self was ?Transfer@CPersistContext_00c148c0@@QAEXPAX0@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void PKCDeferredBank::SetMapHandleGain(unsigned int handle, float gain)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    m_pResources->SetEntryValue(handle, gain);
}
