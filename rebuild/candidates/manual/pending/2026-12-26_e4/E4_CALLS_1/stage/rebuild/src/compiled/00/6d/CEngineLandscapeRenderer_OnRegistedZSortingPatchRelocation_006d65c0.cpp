// CTCHeroExperience::SetExperienceSpentOnStat(EHeroTrainableStatType, long) -- store the experience spent on one trainable stat
// Leaf: ?SetExperienceSpentOnStat@CTCHeroExperience@@QAEXW4EHeroTrainableStatType@@J@Z
// Retail: Fable.exe @ 0x006D65C0, `ExperienceSpentOnStats[stat] = amount` (+0x44). The name is the PDB's; the only caller in Fable.exe is
//   CTCInventoryExperience::UpdateExternalExperienceSpendStat 0x00572672. Was the made-up S::M (label "OnRegistedZSortingPatchRelocation", propagated).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_SETSPENTONSTAT
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

void CTCHeroExperience::SetExperienceSpentOnStat(EHeroTrainableStatType stat, long amount)
{
    ExperienceSpentOnStats[stat] = amount;
}
