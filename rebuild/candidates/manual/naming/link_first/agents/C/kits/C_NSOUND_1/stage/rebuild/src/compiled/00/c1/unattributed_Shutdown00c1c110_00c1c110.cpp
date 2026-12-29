// CAudioResources::Tick() -- EH-framed: under the lock 0x0143BAFC one CODA_Process; then, under the module's lock 0x0143BB14, the playbacks of the event manager and the timed update of the sound system
// Leaf: ?Tick@CAudioResources@@UAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1C110, 129 bytes. No call reaches it; it is the only slot of the class table 0x012B3290.
// Name: descriptive (libpk has no PDB or RTTI). The landed class table of CAudioResources (libpk/CAudioResources.h, rows 0x00C1C230 and 0x00C1C700) calls slot 0
//   Tick: the 50 Hz timer of CSoundEventManager has the audio resources as its target. Was ?Shutdown@CAIStateGroup_JackOfBladesBase_00c1c110@@QAEXXZ.
// Callees: CODA_Process 0x00C336A0 (it cannot throw, so the first lock has no EH state), CSoundEventManager::UpdatePlaybacks 0x00C11F50, CSoundSystem::TimerUpdate 0x00C092D0.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_UPDATEPLAYBACKS
#define FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"
#include "libpk/CAudioResources.h"
#define FABLE_RETAIL_CODA_API
#include "engine/CodaPositionApi.h"   // the CODA C API
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14
extern PKCCriticalSection g_soundLock;            // 0x0143BAFC

void CAudioResources::Tick()
{
    {
        PKCProtectionInstance processLock(&g_soundLock);
        CODA_Process();
    }
    PKCProtectionInstance lock(&g_soundSystemLock);
    PManager->UpdatePlaybacks();
    PManager->Owner->TimerUpdate();
}
