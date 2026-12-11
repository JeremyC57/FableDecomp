// Leaf: ??0CCriticalSectionLock@@QAE@AAU_RTL_CRITICAL_SECTION@@_N@Z
#define FABLE_RETAIL_FILE_INSTALLER_SHUTDOWN_PASS32
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#include "engine/Win32Types.h"
#include "engine/CCriticalSectionLock.h"

CCriticalSectionLock::CCriticalSectionLock(_RTL_CRITICAL_SECTION& section, bool tryOnly)
    : CriticalSection(section)
{
    if (tryOnly) {
        Locked = TryEnterCriticalSection(&CriticalSection) != 0;
    } else {
        EnterCriticalSection(&CriticalSection);
        Locked = true;
    }
}
