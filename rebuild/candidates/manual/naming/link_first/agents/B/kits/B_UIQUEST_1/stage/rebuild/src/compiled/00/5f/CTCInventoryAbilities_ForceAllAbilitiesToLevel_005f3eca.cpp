// CTCInventoryAbilities::ForceAllAbilitiesToLevel(long level) -- sets every potentially available ability to the given level (ForceAbilityLevelTo clamps it)
// Leaf: ?ForceAllAbilitiesToLevel@CTCInventoryAbilities@@QAEXJ@Z
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F3ECA, length 74 bytes.
// Callees: CTCInventoryAbilities::IsAbilityPotentiallyAvailable(EHeroAbility) @ 0x005EE02E,
//          CTCInventoryAbilities::ForceAbilityLevelTo(EHeroAbility, long) @ 0x005EEF84.
// Pragma: optimize("s", on) -- size TU (unaligned loop head).
// Layout: engine/CTCInventoryAbilities.h (Abilities, vector<pair<long, CDefPointer<const CHeroAbilityDef> > >, at +0x160).
// Shape: a signed index over the signed element count re-evaluated per iteration (`sar eax,3 ; jl`; the
//        entry test `0 < size()` folds to `test eax,0FFFFFFF8h ; jle`).
//        The level is forwarded with a pass-through `push [esp+0Ch]`.

#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LEVELUP
#define FABLE_RETAIL_CTCINVENTORYABILITIES_FORCELEVEL
#define FABLE_RETAIL_CTCINVENTORYABILITIES_FORCEALLLEVELS_DECL
#include "engine/CTCInventoryAbilities.h"

void CTCInventoryAbilities::ForceAllAbilitiesToLevel(long level)
{
    for (long ability = 0; ability < (long)Abilities.size(); ++ability) {
        if (IsAbilityPotentiallyAvailable((EHeroAbility)ability))
            ForceAbilityLevelTo((EHeroAbility)ability, level);
    }
}
