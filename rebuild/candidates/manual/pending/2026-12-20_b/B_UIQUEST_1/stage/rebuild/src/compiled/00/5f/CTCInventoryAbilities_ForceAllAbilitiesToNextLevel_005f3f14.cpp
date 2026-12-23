// CTCInventoryAbilities::ForceAllAbilitiesToNextLevel() -- raises every potentially available ability by one level (ForceAbilityLevelTo clamps it)
// Leaf: ?ForceAllAbilitiesToNextLevel@CTCInventoryAbilities@@QAEXXZ
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F3F14, length 79 bytes.
// Callees: CTCInventoryAbilities::IsAbilityPotentiallyAvailable(EHeroAbility) @ 0x005EE02E,
//          CTCInventoryAbilities::ForceAbilityLevelTo(EHeroAbility, long) @ 0x005EEF84.
// Pragma: optimize("s", on) -- size TU (unaligned loop head).
// Layout: engine/CTCInventoryAbilities.h (Abilities, vector<pair<long, CDefPointer<const CHeroAbilityDef> > >, at +0x160).
// Shape: a signed index over the signed element count re-evaluated per iteration (`sar eax,3 ; jl`; the
//        entry test `0 < size()` folds to `test eax,0FFFFFFF8h ; jle`).
//        The current level is read through the element (`first[i].Level + 1`).

#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LEVELUP
#define FABLE_RETAIL_CTCINVENTORYABILITIES_FORCELEVEL
#define FABLE_RETAIL_CTCINVENTORYABILITIES_FORCEALLLEVELS_DECL
#include "engine/CTCInventoryAbilities.h"

void CTCInventoryAbilities::ForceAllAbilitiesToNextLevel()
{
    for (long ability = 0; ability < (long)Abilities.size(); ++ability) {
        if (IsAbilityPotentiallyAvailable((EHeroAbility)ability))
            ForceAbilityLevelTo((EHeroAbility)ability, Abilities[ability].first + 1);
    }
}
