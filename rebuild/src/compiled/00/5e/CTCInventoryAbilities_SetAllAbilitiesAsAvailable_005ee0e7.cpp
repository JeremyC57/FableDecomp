// CTCInventoryAbilities::SetAllAbilitiesAsAvailable(bool available) -- the hero learns every ability from 1 on that is potentially available to him
// Leaf: ?SetAllAbilitiesAsAvailable@CTCInventoryAbilities@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EE0E7, 79 bytes, `ret 4` (the argument is not read); size TU (unaligned loop head).
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb.
// Callees: IsAbilityPotentiallyAvailable(EHeroAbility) const 0x005EE02E, CThingPlayerCreature::LearnAbility(EHeroAbility, bool, long, bool)
//   0x006AC690 on the parent thing (the owner of this component is the hero, a CThingPlayerCreature).
// Shape: a signed index compared with the signed element count, read again per pass (`sar eax,3 ; jl`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LEVELUP
#define FABLE_RETAIL_CTCINVENTORYABILITIES_AVAILABLEDEFS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_LEARNABILITY
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventoryAbilities.h"
#pragma optimize("s", on)

void CTCInventoryAbilities::SetAllAbilitiesAsAvailable(bool)
{
    for (long ability = 1; ability < (long)Abilities.size(); ++ability) {
        if (IsAbilityPotentiallyAvailable((EHeroAbility)ability))
            static_cast<CThingPlayerCreature*>(ParentThing)->LearnAbility((EHeroAbility)ability, true, -1, true);
    }
}
