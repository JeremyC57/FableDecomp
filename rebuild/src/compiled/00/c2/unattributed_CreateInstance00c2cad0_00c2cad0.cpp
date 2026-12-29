// CSoundAtmos::Play(unsigned int, float, const LHA::CVector&, bool, bool) -- under the library's lock, takes the next event handle and starts an instance at a copy of the position
// Leaf: ?Play@CSoundAtmos@@UAEHIMABVCVector@LHA@@_N1@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CAD0, 174 bytes.
// Identity: slot 2 of LHA::CAtmos (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B46FC; the class name CSoundAtmos is descriptive.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?CreateInstance@CCombat_00c2cad0@@QAEPAXPAX0PBUC3DVector_00c2cad0@@00@Z.
#define FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14
#include "libpk/CSoundSystemOwner.h"              // CSoundSystem, CSoundEventManager
#include "engine/LHA_CEventPlayOptions.h"         // LHA::CVector

int CSoundAtmos::Play(unsigned int id, float gain, const LHA::CVector& position, bool a, bool b)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    LHA::CVector local(position);
    long handle = m_pSystem->m_pSoundSystem->EventManager->m_nextId++;
    return m_pSystem->m_pInstances->CreateInstance(this, handle, id, gain, &local, a, b);
}
