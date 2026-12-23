#include "libpk/CSoundAtmos.h"
#include "libpk/CSoundSystemOwner.h"
#include "engine/LHA_CEventPlayOptions.h"
extern PKCCriticalSection g_lock_0143bb14;
class CInst { public: int CreateInstance(CSoundAtmos* atmos, long handle, unsigned int id, float gain, const LHA::CVector* position, bool a, bool b); };   // 0x00C2BB10
int CSoundAtmos::Play(unsigned int id, float gain, const LHA::CVector& position, bool a, bool b)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    LHA::CVector copy(position);
    long handle = reinterpret_cast<CSoundSystem*>(m_pSystem->m_pSoundSystem)->EventManager->m_nextId++;
    return reinterpret_cast<CInst*>(m_pSystem->m_pInstances)->CreateInstance(this, handle, id, gain, &copy, a, b);
}
