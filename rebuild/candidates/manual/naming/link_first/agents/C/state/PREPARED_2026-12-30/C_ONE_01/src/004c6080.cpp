// CBulletTimeManager::PrepareForLoad
// Leaf: ?PrepareForLoad@CBulletTimeManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C6080, 57 bytes. FableWin.pdb ?PrepareForLoad@CBulletTimeManager@@QAEXXZ.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
class CWorld;
class CPlayerManager;
class CBulletTimeManager {
public:
    class CBulletTimeInfo {
    public:
        float Multiplier;
        float SoundPitch;
    };
    std::map<void*, CBulletTimeInfo> BulletTimeInfoMap;      // +0x00 (_M_erase 0x004AA650)
    bool            Override;                                // +0x0C
    bool            UseDefaultMultiplier;                    // +0x0D
    long            LastStrikeActionTick;                    // +0x10
    CWorld*         World;                                   // +0x14
    CPlayerManager* PlayerManager;                           // +0x18
    void PrepareForLoad();
};
void CBulletTimeManager::PrepareForLoad()
{
    Override = false;
    UseDefaultMultiplier = true;
    LastStrikeActionTick = 0;
    BulletTimeInfoMap.clear();
}
