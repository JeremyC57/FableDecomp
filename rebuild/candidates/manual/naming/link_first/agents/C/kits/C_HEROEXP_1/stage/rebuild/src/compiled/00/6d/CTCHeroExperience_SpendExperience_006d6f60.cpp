// CTCHeroExperience::SpendExperience(EHeroTrainableStatType stat, long amount) -- pays from the points of the category of the stat
// Leaf: ?SpendExperience@CTCHeroExperience@@QAEXW4EHeroTrainableStatType@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D6F60, 59 bytes, thiscall, `ret 8`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// TU: this file defines six functions in the order of Fable.exe: GetStatExperience 0x006D6510, SpendExperience(EHeroExperienceStatCategory, long) 0x006D6590,
//   GetTrainableStatMaxLevel 0x006D6770, GetCategoryTrainableStatIsIn 0x006D6850, this one, and GetTrainableStatPossibleLevelUpAmount 0x006D6FA0. Fable.exe expands
//   the first four in the last two. The files of the other five include this one. Both PDBs have all six in tc_hero_experience.obj.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_SPENDEXPERIENCE
#define FABLE_RETAIL_CHEROSTATSDEF_STATLEVELS
#define FABLE_RETAIL_CHEROCOMBATDEF_BLOCK_THRESHOLDS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroStatsDef.h"

long CTCHeroExperience::GetStatExperience(EHeroExperienceStatCategory stat_category) const
{
    return StatExperiencePoints[stat_category];
}

void CTCHeroExperience::SpendExperience(EHeroExperienceStatCategory category, long amount)
{
    StatExperiencePoints[category] -= amount;
    if (StatExperiencePoints[category] < 0) {
        ExperiencePointsAvailableToSpend += StatExperiencePoints[category];
        StatExperiencePoints[category] = 0;
    }
}

long CTCHeroExperience::GetTrainableStatMaxLevel(EHeroTrainableStatType stat) const
{
    const std::vector<CAbilityTrackLevelDef>& abilities = PHeroStatsDef->StatLevels[stat].Abilities;
    long max_level = (abilities.end() - abilities.begin()) - 1;
    if (max_level < 0)
        max_level = 0;
    return max_level;
}

EHeroExperienceStatCategory CTCHeroExperience::GetCategoryTrainableStatIsIn(EHeroTrainableStatType stat) const
{
    return PHeroStatsDef->StatLevels[stat].ExperienceStat;
}

void CTCHeroExperience::SpendExperience(EHeroTrainableStatType stat, long amount)
{
    SpendExperience(GetCategoryTrainableStatIsIn(stat), amount);
}

long CTCHeroExperience::GetTrainableStatPossibleLevelUpAmount(EHeroTrainableStatType stat_type, float& remainder)
{
    long general_exp = GetExperiencePointsAvailableToSpend();
    remainder = 0.0f;
    long stat_exp = GetStatExperience(GetCategoryTrainableStatIsIn(stat_type)) + general_exp;
    long LevelUp = 1;
    while (true) {
        if (TrainableStatLevels[stat_type] + LevelUp > GetTrainableStatMaxLevel(stat_type))
            return GetTrainableStatMaxLevel(stat_type) - TrainableStatLevels[stat_type];
        long NextLevelCost = PHeroStatsDef->StatLevels[stat_type].Abilities[TrainableStatLevels[stat_type] + LevelUp].ExperienceCost;
        if (stat_exp < NextLevelCost) {
            remainder = (float)stat_exp / NextLevelCost;
            break;
        } else
            stat_exp -= NextLevelCost;
        LevelUp++;
    }
    LevelUp--;
    return LevelUp;
}
