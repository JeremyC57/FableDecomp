// CSoundSystem::Update() -- one step of the sound library under its lock: drops the owners that nobody uses, then updates the mixer, the events and, when there is one, the atmosphere system
// Leaf: ?Update@CSoundSystem@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C091F0, 116 bytes, EH frame (the lock).
// Identity (descriptive names, libpk is in no PDB name set and has no RTTI): `this` is the sound system of table 0x012B1E24. The two callers are its own pumps:
//   0x00C092AA in Process 0x00C09270, when the timer does not drive it (+0x74 is 0), and 0x00C09345 in TimerUpdate 0x00C092D0, when GetTickCount has
//   passed +0x78.
// Callees: PurgeUnreferencedOwners 0x00C091A0, CAudioParamBlock::Update 0x00C0AF20 on +0x34, CSoundEventManager::Update 0x00C12880 on +0x38,
//   PKCDeferredBank::Advance 0x00C14DD0 on +0x64.
#define FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS
#define FABLE_RETAIL_CSOUNDSYSTEM_PURGE_OWNERS
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundAtmos.h"
#include "libpk/CSoundSystemOwner.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundSystem::Update()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    PurgeUnreferencedOwners();
    Params->Update();
    EventManager->Update();
    if (Atmos)
        static_cast<PKCDeferredBank*>(Atmos)->Advance();
}
