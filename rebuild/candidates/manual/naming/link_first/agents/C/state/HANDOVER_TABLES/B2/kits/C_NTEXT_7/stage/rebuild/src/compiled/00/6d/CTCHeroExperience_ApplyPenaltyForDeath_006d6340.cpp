// CTCHeroExperience::ApplyPenaltyForDeath() -- dying costs half of the unspent experience; the same amount leaves the lifetime total
// Leaf: ?ApplyPenaltyForDeath@CTCHeroExperience@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D6340, 26 bytes. Name: Ego_r.pdb and FableWin.pdb.
// TotalExperiencePoints stands at +0x10, ExperiencePointsAvailableToSpend at +0x14; the half is a signed division (`cdq ; sub ; sar`).
#define FABLE_RETAIL_CTCHEROEXPERIENCE_APPLYPENALTYFORDEATH_DECL
#include "engine/CTCHeroExperience.h"

void CTCHeroExperience::ApplyPenaltyForDeath()
{
    long penalty = ExperiencePointsAvailableToSpend / 2;
    ExperiencePointsAvailableToSpend -= penalty;
    TotalExperiencePoints -= penalty;
}
