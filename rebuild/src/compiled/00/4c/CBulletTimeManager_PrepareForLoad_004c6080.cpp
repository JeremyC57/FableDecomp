// CBulletTimeManager::PrepareForLoad
// Leaf: ?PrepareForLoad@CBulletTimeManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C6080, 57 bytes. FableWin.pdb ?PrepareForLoad@CBulletTimeManager@@QAEXXZ.
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#define FABLE_RETAIL_CBULLETTIMEMANAGER_PREPAREFORLOAD
#include "engine/CBulletTimeManager.h"
void CBulletTimeManager::PrepareForLoad()
{
    Override = false;
    UseDefaultMultiplier = true;
    LastStrikeActionTick = 0;
    BulletTimeInfoMap.clear();
}
