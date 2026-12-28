// CTCHeroExperience::ModifyTrainableStatLevel(EHeroTrainableStatType, long) -- add to the level of one trainable stat
// Leaf: ?ModifyTrainableStatLevel@CTCHeroExperience@@QAEXW4EHeroTrainableStatType@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D6810. Name: FableWin.pdb and Ego_r.pdb.
// Layout: TrainableStatLevels +0x24.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_MODIFYLEVEL
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
void CTCHeroExperience::ModifyTrainableStatLevel(EHeroTrainableStatType stat, long change)
{
    TrainableStatLevels[stat] += change;
}
