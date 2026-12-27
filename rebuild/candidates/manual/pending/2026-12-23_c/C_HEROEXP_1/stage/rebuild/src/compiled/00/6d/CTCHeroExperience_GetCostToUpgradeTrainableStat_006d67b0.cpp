// CTCHeroExperience::GetCostToUpgradeTrainableStat(EHeroTrainableStatType stat) const -- the cost of the next level, -1 at the highest
// Leaf: ?GetCostToUpgradeTrainableStat@CTCHeroExperience@@QBEJW4EHeroTrainableStatType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D67B0, 86 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CHEROSTATSDEF_STATLEVELS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroStatsDef.h"

long CTCHeroExperience::GetCostToUpgradeTrainableStat(EHeroTrainableStatType stat) const
{
    if ((unsigned long)TrainableStatLevels[stat] < PHeroStatsDef->StatLevels[stat].Abilities.size() - 1)
        return PHeroStatsDef->StatLevels[stat].Abilities[TrainableStatLevels[stat] + 1].ExperienceCost;
    return -1;
}
