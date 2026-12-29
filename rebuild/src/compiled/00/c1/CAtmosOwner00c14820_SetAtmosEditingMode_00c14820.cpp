// PKCDeferredBank::SetMapBlendTime(float) -- under the library's lock, how long the map system blends
// Leaf: ?SetMapBlendTime@PKCDeferredBank@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14820, 49 bytes.
// Identity: slot 7 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void PKCDeferredBank::SetMapBlendTime(float time)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    m_pResources->m_blendTime = time;
}
