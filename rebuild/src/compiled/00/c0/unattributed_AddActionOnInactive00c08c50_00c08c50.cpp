// Leaf: ?EnableMusicSystem@CSoundSystem@@UAEXABVCInitialiseMusicOptions@LHA@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"
extern PKCCriticalSection g_soundSystemLock;

void CSoundSystem::EnableMusicSystem(const LHA::CInitialiseMusicOptions& options)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (!Player)
        Player = new CSoundPlayer(this, options, 44100);
}
