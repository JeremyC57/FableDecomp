// PKCDeferredBank::UpdateMaps() -- under the library's lock, marks the map system as changed, so that its next update looks at every map again
// Leaf: ?UpdateMaps@PKCDeferredBank@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14B20, 41 bytes.
// Identity: slot 0 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void PKCDeferredBank::UpdateMaps()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    m_pResources->m_bDirty = true;
}
