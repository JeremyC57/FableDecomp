// PKCDeferredBank::IsMapHandleActive(unsigned int) -- under the library's lock, whether the map system still has an entry with this handle
// Leaf: ?IsMapHandleActive@PKCDeferredBank@@UAE_NI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14970, 103 bytes.
// Identity: slot 5 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

bool PKCDeferredBank::IsMapHandleActive(unsigned int handle)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return m_pResources->HasEntry(handle);
}
