// CMusicManager::UpdateCurrentMusicOffset() -- while the sound system's music is up, store the current track's playback position into its registered-music entry
// Leaf: ?UpdateCurrentMusicOffset@CMusicManager@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BD8A0, 91 bytes (+ int3 padding), plain `ret` (thiscall).
// Sound manager: PSoundManager of engine/CASoundManager.h (0x013B8394) -- slot 49 GetMusicOffset(float&) and the +0x25 MusicEnabled flag
// (FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS, descriptive).
// Callees: CVectorMap<long, CRegisteredMusicEntry>::LowerBound(const long&) @ 0x006BE5E0, inside the expanded Find.
// Shape: the global read once into a local (ebp, reused after the LowerBound call); the end is read again for the `!= end()` test
// (`cmp esi,[ebx+20h]`); the position lands in a `push ecx` frame float.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#include "stlport/fable_containers.h"
#include "engine/CASoundManager.h"
#include "engine/CMusicManager.h"

void CMusicManager::UpdateCurrentMusicOffset()
{
    CASoundManager* sound = PSoundManager;
    if (sound && sound->MusicEnabled) {
        CVectorMap<long, CRegisteredMusicEntry>::iterator it = RegisteredMusic.Find(CurrentMusicID);
        if (it != RegisteredMusic.end()) {
            float offset;
            if (sound->GetMusicOffset(offset))
                it->second.Offset = offset;
        }
    }
}
