// Leaf: ?EnableAtmosSystem@CSoundSystem@@UAEXABVCInitialiseAtmosOptions@LHA@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"
extern PKCCriticalSection g_lock_0143bb14;

void CSoundSystem::EnableAtmosSystem(const LHA::CInitialiseAtmosOptions& options)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    if (Atmos) {
        reinterpret_cast<PKCDeferredBank*>(Atmos)->Owner->GameMap = options.GameMap;
        return;
    }
    if (options.GameMap)
        Atmos = reinterpret_cast<LHA::CAtmosSystem*>(new PKCDeferredBank(this, options, LimitA));
}
