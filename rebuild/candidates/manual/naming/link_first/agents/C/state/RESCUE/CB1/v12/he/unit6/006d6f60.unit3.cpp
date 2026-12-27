// CTCHeroExperience::SpendExperience(EHeroTrainableStatType stat, long amount) -- pays from the points of the category of the stat
// Leaf: ?SpendExperience@CTCHeroExperience@@QAEXW4EHeroTrainableStatType@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D6F60, 59 bytes, thiscall, `ret 8`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// TU: the overload for the category (0x006D6590) and GetCategoryTrainableStatIsIn (0x006D6850) are functions of their own before this one in Fable.exe, and are
//   expanded here. This file defines all three in that order; the files of the other two include it.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_BLOCK_THRESHOLDS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_SPENDEXPERIENCE
#define FABLE_RETAIL_CHEROSTATSDEF_STATLEVELS
#define FABLE_RETAIL_CHEROCOMBATDEF_BLOCK_THRESHOLDS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

void CTCHeroExperience::SpendExperience(EHeroExperienceStatCategory category, long amount)
{
    StatExperiencePoints[category] -= amount;
    if (StatExperiencePoints[category] < 0) {
        ExperiencePointsAvailableToSpend += StatExperiencePoints[category];
        StatExperiencePoints[category] = 0;
    }
}

EHeroExperienceStatCategory CTCHeroExperience::GetCategoryTrainableStatIsIn(EHeroTrainableStatType stat) const
{
    return PHeroStatsDef->StatLevels[stat].ExperienceStat;
}

void CTCHeroExperience::SpendExperience(EHeroTrainableStatType stat, long amount)
{
    SpendExperience(GetCategoryTrainableStatIsIn(stat), amount);
}
