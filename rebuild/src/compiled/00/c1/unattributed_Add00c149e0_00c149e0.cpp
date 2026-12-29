// PKCDeferredBank::RemoveMapHandle(unsigned int) -- under the library's lock, takes the entry with this handle out of the map system
// Leaf: ?RemoveMapHandle@PKCDeferredBank@@UAEXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C149E0, 97 bytes.
// Identity: slot 6 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void PKCDeferredBank::RemoveMapHandle(unsigned int handle)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    m_pResources->ReleaseByKey(handle);
}
