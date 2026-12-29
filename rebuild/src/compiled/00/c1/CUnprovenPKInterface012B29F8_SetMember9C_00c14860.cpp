// PKCDeferredBank::SetSFXDampingDistance(float) -- under the library's lock, the distance from which sound effects are damped
// Leaf: ?SetSFXDampingDistance@PKCDeferredBank@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14860, 46 bytes.
// Identity: slot 8 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void PKCDeferredBank::SetSFXDampingDistance(float distance)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    m_sfxDampingDistance = distance;
}
