// CTCHeroExperience::ForceTrainableStatExperienceTo(EHeroExperienceStatCategory category, long experience) -- set one category's experience, never below 0
// Leaf: ?ForceTrainableStatExperienceTo@CTCHeroExperience@@QAEXW4EHeroExperienceStatCategory@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D6830; Ego_r.pdb and FableWin.pdb name; the user 0x0056F4BA has it.
#include "engine/EHeroExperienceStatCategory.h"
class CTCHeroExperience { public:
    char pad[0x18];
    long* stats;   /* +0x18 */
    void ForceTrainableStatExperienceTo(EHeroExperienceStatCategory category, long value);
};

void CTCHeroExperience::ForceTrainableStatExperienceTo(EHeroExperienceStatCategory category, long value)
{
    if (value < 0)
        value = 0;
    stats[category] = value;
}
