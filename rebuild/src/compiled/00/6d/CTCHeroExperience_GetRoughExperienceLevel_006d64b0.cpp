// CTCHeroExperience::GetRoughExperienceLevel() const -- the number of level thresholds that the experience has reached
// Leaf: ?GetRoughExperienceLevel@CTCHeroExperience@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D64B0, 56 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CREATOR_UPDATE_PASS29
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_LEVELTITLES
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroExperienceDef.h"

long CTCHeroExperience::GetRoughExperienceLevel() const
{
    unsigned long level;
    for (level = 0; level < PDef->ExperienceLevelThresholds.size(); ++level)
        if (TotalExperiencePoints < PDef->ExperienceLevelThresholds[level])
            break;
    return level;
}
