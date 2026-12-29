// CSoundAtmosChannel::SetGain(float, float) -- under the library's lock, lets the gain move to a new value within a time
// Leaf: ?SetGain@CSoundAtmosChannel@@UAEXMM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38600, 104 bytes.
// Identity: slot 1 of LHA::CChannel (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B53B0; the class name CSoundAtmosChannel is descriptive.
// Naming (kit C_ATMOS_1, 2026-12-26): the self was ?SetGain@CConstraintRepeat_00c38470@@UAEXMM@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundAtmosChannel::SetGain(float gain, float time)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    m_gain.SetTarget(gain, 0.0f, time);
}
