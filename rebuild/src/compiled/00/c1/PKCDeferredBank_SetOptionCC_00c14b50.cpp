// PKCDeferredBank::MuteMaps(bool) -- under the library's lock, mutes the maps or lets them sound again; a change marks the map system as changed
// Leaf: ?MuteMaps@PKCDeferredBank@@UAEX_N@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14B50, 109 bytes.
// Identity: slot 1 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
// Naming (kit C_ATMOS_1, 2026-12-26): the self was ?SetOptionCC@PKCDeferredBank@@UAEX_N@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void PKCDeferredBank::MuteMaps(bool mute)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (m_pResources->m_bMuted == mute)
        return;
    m_pResources->m_bMuted = mute;
    m_pResources->m_bDirty = true;
}
