// Leaf: ?EnableAtmosSystem@CSoundSystem@@UAEXABVCInitialiseAtmosOptions@LHA@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
extern PKCCriticalSection g_soundSystemLock;

void CSoundSystem::EnableAtmosSystem(const LHA::CInitialiseAtmosOptions& options)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (Atmos) {
        static_cast<PKCDeferredBank*>(Atmos)->m_pResources->m_pGameMap = options.GameMap;
        return;
    }
    if (options.GameMap)
        Atmos = new PKCDeferredBank(this, options, LimitA);
}
