// CSoundAtmos::AddToMapSystem(unsigned int, float, float, float, float, float) -- under the library's lock, hands itself and the values to the map system; the last value goes second
// Leaf: ?AddToMapSystem@CSoundAtmos@@UAEHIMMMMM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CA40, 130 bytes.
// Identity: slot 6 of LHA::CAtmos (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B46FC; the class name CSoundAtmos is descriptive.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?CreateParryBlockEvent@CCombat_00c2ca40@@QAEPAXPAX00000@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

int CSoundAtmos::AddToMapSystem(unsigned int id, float a, float b, float c, float d, float e)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return m_pSystem->m_pResources->AddEntry(this, id, e, a, b, c, d);
}
