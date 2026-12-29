// Leaf: ?Process@CSoundSystem@@UAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"
extern PKCCriticalSection g_soundSystemLock;

void CSoundSystem::Process()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (!LimitB) Update();
}
