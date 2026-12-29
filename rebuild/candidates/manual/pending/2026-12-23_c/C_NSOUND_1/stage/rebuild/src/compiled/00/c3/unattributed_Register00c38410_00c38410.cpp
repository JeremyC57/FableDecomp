// CSoundAtmosChannel::DeleteMe() -- under the library's lock, the atmosphere deletes this channel
// Leaf: ?DeleteMe@CSoundAtmosChannel@@UAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38410, 91 bytes.
// Identity: slot 0 of LHA::CChannel (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B53B0; the class name CSoundAtmosChannel is descriptive.
// Naming (kit C_ATMOS_1, 2026-12-26): the self was ?DeleteMe@CConstraintRepeat_00c38470@@UAEXXZ.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundAtmosChannel::DeleteMe()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    m_pAtmos->DeleteChannel(this);
}
