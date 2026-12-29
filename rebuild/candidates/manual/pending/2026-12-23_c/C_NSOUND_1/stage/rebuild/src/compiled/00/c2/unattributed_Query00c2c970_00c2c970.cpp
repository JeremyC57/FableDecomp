// CSoundAtmos::GetChannelCount() -- under the library's lock, the count of the channel list
// Leaf: ?GetChannelCount@CSoundAtmos@@UAEIXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C970, 95 bytes.
// Identity: slot 3 of LHA::CAtmos (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B46FC; the class name CSoundAtmos is descriptive.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?Query@CHTE_Executioner_00c2c970@@QAEJXZ.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

unsigned int CSoundAtmos::GetChannelCount()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return m_channels.GetCount();
}
