// PKCDeferredBank::SetSFXDampingWeight(float) -- under the library's lock, how much sound effects are damped
// Leaf: ?SetSFXDampingWeight@PKCDeferredBank@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14890, 46 bytes.
// Identity: slot 9 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void PKCDeferredBank::SetSFXDampingWeight(float weight)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    m_sfxDampingWeight = weight;
}
