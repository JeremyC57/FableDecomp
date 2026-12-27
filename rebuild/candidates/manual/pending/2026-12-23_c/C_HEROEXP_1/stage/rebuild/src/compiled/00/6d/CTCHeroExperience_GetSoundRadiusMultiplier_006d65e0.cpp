// CTCHeroExperience::GetSoundRadiusMultiplier() const -- the multiplier for the stealth level
// Leaf: ?GetSoundRadiusMultiplier@CTCHeroExperience@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D65E0, 61 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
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

float CTCHeroExperience::GetSoundRadiusMultiplier() const
{
    return PHeroStatsDef->SoundDistanceMultiplierPerStealthLevel[
        std::min(GetTrainableStatLevel(HERO_STAT_SKILL_STEALTH), (long)PHeroStatsDef->SoundDistanceMultiplierPerStealthLevel.size() - 1)];
}
