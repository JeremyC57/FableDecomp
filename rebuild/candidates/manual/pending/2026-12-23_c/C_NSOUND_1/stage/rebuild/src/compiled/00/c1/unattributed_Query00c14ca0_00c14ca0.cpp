// PKCDeferredBank::GetAtmosCount() -- under the library's lock, how many atmospheres there are
// Leaf: ?GetAtmosCount@PKCDeferredBank@@UAEIXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14CA0, 95 bytes.
// Identity: slot 15 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

unsigned int PKCDeferredBank::GetAtmosCount()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return m_atmospheres.GetCount();
}
