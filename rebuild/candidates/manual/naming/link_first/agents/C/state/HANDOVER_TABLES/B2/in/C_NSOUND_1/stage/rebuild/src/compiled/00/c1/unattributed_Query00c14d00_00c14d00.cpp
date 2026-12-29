// PKCDeferredBank::GetAtmos(unsigned int) -- under the library's lock, one atmosphere by its place in the list
// Leaf: ?GetAtmos@PKCDeferredBank@@UAEPAVCAtmos@LHA@@I@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14D00, 102 bytes.
// Identity: slot 16 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

LHA::CAtmos* PKCDeferredBank::GetAtmos(unsigned int index)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return m_atmospheres.GetItemByIndex(index);
}
