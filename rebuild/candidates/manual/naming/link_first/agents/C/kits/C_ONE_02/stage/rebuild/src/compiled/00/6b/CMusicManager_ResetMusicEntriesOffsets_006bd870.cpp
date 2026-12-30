// CMusicManager::ResetMusicEntriesOffsets() -- clear the start offset of every registered music entry
// Leaf: ?ResetMusicEntriesOffsets@CMusicManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BD870, length 32 bytes.
// Shape: no frame, the last pointer re-read into esi each iteration, the loop head aligned, `ret`.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CMusicManager.h"

void CMusicManager::ResetMusicEntriesOffsets()
{
    for (CVectorMap<long, CRegisteredMusicEntry>::iterator it = RegisteredMusic.begin(); it != RegisteredMusic.end(); ++it)
        it->second.Offset = 0.0f;
}
