// CSoundAtmos::Play(unsigned int, float, const LHA::CVector&, bool, bool) -- under the library's lock, takes the next event handle and starts an instance at a copy of the position
// Leaf: ?Play@CSoundAtmos@@UAEHIMABVCVector@LHA@@_N1@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CAD0, 174 bytes.
// Identity: slot 2 of LHA::CAtmos (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B46FC; the class name CSoundAtmos is descriptive.
// Naming (kit C_ATMOS_1, 2026-12-23): the self was ?CreateInstance@CCombat_00c2cad0@@QAEPAXPAX0PBUC3DVector_00c2cad0@@00@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14
#include "libpk/CSoundSystemOwner.h"              // CSoundSystem, CSoundEventManager
#include "engine/LHA_CEventPlayOptions.h"         // LHA::CVector
struct CFactory_00c2cad0 { int Create(CSoundAtmos* atmos, long handle, unsigned int id, float gain, const LHA::CVector* position, bool a, bool b); };   // 0x00C2BB10, a member of the instance registry

int CSoundAtmos::Play(unsigned int id, float gain, const LHA::CVector& position, bool a, bool b)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    LHA::CVector local(position);
    long handle = m_pSystem->m_pSoundSystem->EventManager->m_nextId++;
    return static_cast<CFactory_00c2cad0*>(static_cast<void*>(m_pSystem->m_pInstances))->Create(this, handle, id, gain, &local, a, b);
}
