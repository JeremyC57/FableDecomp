// Leaf: ?GetMusicSystem@CSoundSystem@@UAEPAVCMusicSystem@LHA@@XZ
// Flags: /O2 /Oy /W3
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"

LHA::CMusicSystem* CSoundSystem::GetMusicSystem()
{
    return reinterpret_cast<LHA::CMusicSystem*>(Player);
}
