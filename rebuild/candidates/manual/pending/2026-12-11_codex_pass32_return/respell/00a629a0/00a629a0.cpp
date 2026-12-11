// Leaf: ??1CCriticalSectionLock@@QAE@XZ
#define FABLE_RETAIL_FILE_INSTALLER_SHUTDOWN_PASS32
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#include "engine/Win32Types.h"
#include "engine/CCriticalSectionLock.h"

CCriticalSectionLock::~CCriticalSectionLock()
{
    if (Locked) {
        LeaveCriticalSection(&CriticalSection);
        Locked = false;
    }
}
