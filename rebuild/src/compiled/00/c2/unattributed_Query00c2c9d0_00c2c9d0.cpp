// CSoundAtmos::GetChannel(unsigned int) -- under the library's lock, one channel of the list by its index
// Leaf: ?GetChannel@CSoundAtmos@@UAEPAVCChannel@LHA@@I@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C9D0, 102 bytes.
// Identity: slot 4 of LHA::CAtmos (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B46FC; the class name CSoundAtmos is descriptive.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?Query@CHTE_Executioner_00c2c9d0@@QAEJPAX@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

LHA::CChannel* CSoundAtmos::GetChannel(unsigned int index)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return m_channels.GetItemByIndex(index);
}
