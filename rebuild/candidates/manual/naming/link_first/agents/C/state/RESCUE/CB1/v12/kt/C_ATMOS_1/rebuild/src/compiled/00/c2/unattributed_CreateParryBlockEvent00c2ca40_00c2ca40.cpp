// CSoundAtmos::AddToMapSystem(unsigned int, float, float, float, float, float) -- under the library's lock, hands itself and the values to the map system; the last value goes second
// Leaf: ?AddToMapSystem@CSoundAtmos@@UAEHIMMMMM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CA40, 130 bytes.
// Identity: slot 6 of LHA::CAtmos (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B46FC; the class name CSoundAtmos is descriptive.
// Naming (kit C_ATMOS_1, 2026-12-23): the self was ?CreateParryBlockEvent@CCombat_00c2ca40@@QAEPAXPAX00000@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14
struct CEventFactory_00c2ca40 { int Create(CSoundAtmos* atmos, unsigned int id, float e, float a, float b, float c, float d); };   // 0x00C2A490, a member of the map system

int CSoundAtmos::AddToMapSystem(unsigned int id, float a, float b, float c, float d, float e)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    return static_cast<CEventFactory_00c2ca40*>(static_cast<void*>(m_pSystem->m_pResources))->Create(this, id, e, a, b, c, d);
}
