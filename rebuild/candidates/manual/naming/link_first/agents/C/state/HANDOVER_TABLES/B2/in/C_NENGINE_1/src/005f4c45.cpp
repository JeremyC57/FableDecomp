// CTCInventoryAbilities::GetAvailableAbilityDefs(std::vector<CDefPointer<const CHeroAbilityDef> >& defs) const -- appends the def of every ability with a level that is potentially available
// Leaf: ?GetAvailableAbilityDefs@CTCInventoryAbilities@@QBEXAAV?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F4C45, 74 bytes, `ret 4`; size TU (unaligned loop head).
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb.
// Callees: IsAbilityPotentiallyAvailable(EHeroAbility) const 0x005EE02E, vector<CDefPointer<const CHeroAbilityDef> >::push_back 0x005FA3A5.
// Shape: an iterator loop with end() read again per pass; the iterator is the only local (FableWin.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LEVELUP
#define FABLE_RETAIL_CTCINVENTORYABILITIES_AVAILABLEDEFS
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CHeroAbilityDef.h"
#pragma optimize("s", on)

void CTCInventoryAbilities::GetAvailableAbilityDefs(std::vector<CDefPointer<const CHeroAbilityDef> >& defs) const
{
    for (std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::const_iterator it = Abilities.begin(); it != Abilities.end(); ++it) {
        if (it->first > -1 && !it->second.IsNull() && IsAbilityPotentiallyAvailable(it->second->Ability))
            defs.push_back(it->second);
    }
}
// The copy of push_back 0x005FA3A5 stands in frame-pointer form, as its home.
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif
