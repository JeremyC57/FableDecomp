// CSoundAtmos::DeleteMe() -- under the library's lock, the system deletes this atmosphere
// Leaf: ?DeleteMe@CSoundAtmos@@UAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C750, 91 bytes.
// Identity: slot 0 of LHA::CAtmos (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B46FC; the class name CSoundAtmos is descriptive.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?Register@CParticleProgram_00c2c750@@QAEXXZ.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundAtmos::DeleteMe()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    m_pSystem->DeleteAtmos(this);
}
