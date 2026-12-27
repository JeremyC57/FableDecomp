// CTCHeroExperience::GetVisibilityMultiplier() const -- the multiplier for the stealth level
// Leaf: ?GetVisibilityMultiplier@CTCHeroExperience@@QBEMXZ
// Calls: GetTrainableStatLevel 0x006D6520.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_BLOCK_THRESHOLDS
#define FABLE_RETAIL_CHEROCOMBATDEF_BLOCK_THRESHOLDS
#define FABLE_RETAIL_CHEROSTATSDEF_VECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroStatsDef.h"

float CTCHeroExperience::GetVisibilityMultiplier() const
{
    return PHeroStatsDef->VisibilityMultiplierPerStealthLevel[
        std::min(GetTrainableStatLevel(HERO_STAT_SKILL_STEALTH), (long)PHeroStatsDef->VisibilityMultiplierPerStealthLevel.size() - 1)];
}
