// CMusicManager::PauseMusic(bool)
// Leaf: ?PauseMusic@CMusicManager@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BD830.
#include "fable_compiler.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CMusicManager.h"

void CMusicManager::PauseMusic(bool pause)
{
    Paused = pause;
}
