// PKCDeferredBank::SetMapSFXRangeOverrides(bool) -- under the library's lock, whether the ranges of map sound effects may be overridden
// Leaf: ?SetMapSFXRangeOverrides@PKCDeferredBank@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14930, 49 bytes.
// Identity: slot 3 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void PKCDeferredBank::SetMapSFXRangeOverrides(bool overrides)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    m_pResources->m_bSFXRangeOverrides = overrides;
}
