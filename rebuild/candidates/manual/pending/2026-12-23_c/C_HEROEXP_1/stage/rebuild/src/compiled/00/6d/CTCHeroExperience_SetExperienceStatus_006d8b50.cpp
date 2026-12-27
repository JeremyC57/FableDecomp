// CTCHeroExperience::SetExperienceStatus(const std::vector<long>& status) -- the totals, the points and the levels from the list, then the abilities
// Leaf: ?SetExperienceStatus@CTCHeroExperience@@QAEXABV?$vector@JV?$allocator@J@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D8B50, 159 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: UpdateAbilitiesForStat 0x006D8170, OnStatLevelChange 0x006D83B0.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_UPGRADESTAT
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

void CTCHeroExperience::SetExperienceStatus(const std::vector<long>& status)
{
    TotalExperiencePoints = status[0];
    ExperiencePointsAvailableToSpend = status[1];
    unsigned int index = 2;
    for (unsigned int i = 0; i < StatExperiencePoints.size(); ++i, ++index)
        StatExperiencePoints[i] = status[index];
    for (unsigned int i = 0; i < TrainableStatLevels.size(); ++i, ++index)
        TrainableStatLevels[i] = status[index];
    for (long stat = 0; stat < NUMBER_OF_TRAINABLE_HERO_STATS; ++stat)
        UpdateAbilitiesForStat((EHeroTrainableStatType)stat, false);
    OnStatLevelChange(false);
}
