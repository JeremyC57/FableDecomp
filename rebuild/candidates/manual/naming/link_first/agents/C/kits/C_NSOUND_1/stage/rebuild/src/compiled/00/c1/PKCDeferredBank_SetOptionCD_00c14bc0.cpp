// PKCDeferredBank::FreezeMaps(bool) -- under the library's lock, freezes the maps or lets them go on; a change marks the map system as changed
// Leaf: ?FreezeMaps@PKCDeferredBank@@UAEX_N@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14BC0, 109 bytes.
// Identity: slot 2 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
// Naming (kit C_ATMOS_1, 2026-12-26): the self was ?SetOptionCD@PKCDeferredBank@@UAEX_N@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void PKCDeferredBank::FreezeMaps(bool freeze)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (m_pResources->m_bFrozen == freeze)
        return;
    m_pResources->m_bFrozen = freeze;
    m_pResources->m_bDirty = true;
}
