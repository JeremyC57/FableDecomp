// CTCInventoryAbilities::GetAbilityStatType(EHeroAbility ability) const -- the experience stat of the ability's def; HERO_STAT_WILL when the ability has no def
// Leaf: ?GetAbilityStatType@CTCInventoryAbilities@@QBE?AW4EHeroExperienceStatCategory@@W4EHeroAbility@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EDEEB, `ret 4`; Abilities +0x160, Stat +0x40. Name: Ego_r.pdb / FableWin.pdb.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LEVELUP
#include "engine/CTCInventoryAbilities.h"
#include "engine/CHeroAbilityDef.h"
#pragma optimize("s", on)

EHeroExperienceStatCategory CTCInventoryAbilities::GetAbilityStatType(EHeroAbility ability) const
{
    const CHeroAbilityDef* def = Abilities[ability].second.Get();
    if (def)
        return def->Stat;
    return HERO_STAT_WILL;
}
