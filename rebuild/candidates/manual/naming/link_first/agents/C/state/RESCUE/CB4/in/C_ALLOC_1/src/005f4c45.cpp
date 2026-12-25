// CTCInventoryAbilities::GetAvailableAbilityDefs(vector<CDefPointer<const CHeroAbilityDef> >&) const -- collects the defs of every owned ability (level > -1) that is potentially available
// Leaf: ?GetAvailableAbilityDefs@CTCInventoryAbilities@@QBEXAAV?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@@Z
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F4C45, length 74 bytes.
// Callees: CTCInventoryAbilities::IsAbilityPotentiallyAvailable(EHeroAbility) @ 0x005EE02E,
//          std::vector<CDefPointer<const CHeroAbilityDef>>::push_back(const CDefPointer&) @ 0x005FA3A5.
// Pragma: optimize("s", on) -- size TU (unaligned loop head).
// Layout: engine/CTCInventoryAbilities.h is the Ego_r.pdb layout (16-byte vectors); in the shipped class Abilities
//         (vector<pair<long level, CDefPointer<const CHeroAbilityDef>>>, 8-byte entries) is at +0x160.
//         Retail CHeroAbilityDef keeps Ability at +0x3C (PDB +0x40).
// Shape: an iterator loop with end() re-read per iteration; the entry's def pointer is bound to a reference
//        once the level test passed (`lea edi,[esi+4]`), null-tested through it, and passed by reference.

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LEVELUP
#define FABLE_RETAIL_CTCINVENTORYABILITIES_GETAVAILABLEABILITYDEFS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "engine/CHeroAbilityDef.h"
#include "engine/CTCInventoryAbilities.h"

void CTCInventoryAbilities::GetAvailableAbilityDefs(std::vector<CDefPointer<const CHeroAbilityDef> >& defs) const
{
    for (std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::const_iterator it = Abilities.begin(); it != Abilities.end(); ++it) {
        if (it->first > -1) {
            const CDefPointer<const CHeroAbilityDef>& def = it->second;
            if (!def.IsNull() && IsAbilityPotentiallyAvailable(def->Ability))
                defs.push_back(def);
        }
    }
}
