// CCriticalSectionLock::Lock() -- enters the critical section, unless this lock holds it already
// Leaf: ?Lock@CCriticalSectionLock@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A62980, 29 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: EnterCriticalSection.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#include "fable_string.h"
#include "engine/CCriticalSectionLock.h"
#include "engine/Win32Types.h"

void CCriticalSectionLock::Lock()
{
    if (!Locked) {
        EnterCriticalSection(&CriticalSection);
        Locked = true;
    }
}
