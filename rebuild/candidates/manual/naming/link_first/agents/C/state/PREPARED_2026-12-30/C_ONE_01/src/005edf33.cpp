// public: bool __thiscall CTCInventoryAbilities::GetButtonAbilityIsSetTo(EHeroAbility, long &) const
// Leaf: ?GetButtonAbilityIsSetTo@CTCInventoryAbilities@@QBE_NW4EHeroAbility@@AAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EDF33.
// Name: as in the PDB name sets; the class is the one of the shared header.
#include "fable_compiler.h"
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EDF33, length 67 bytes.
// Callees: none (the search over AbilityButtons is inlined).
// Pragma: optimize("s", on) -- size TU (`or dword ptr [eax],-1` for the -1 store).
// Layout: engine/CTCInventoryAbilities.h is the Ego_r.pdb layout (16-byte vectors); in the shipped class
//         AbilityButtons (CVectorMap<long, EHeroAbility>: a vector of {button, ability} pairs) starts at +0x16C.
// Retry (Fable landing session): matched once the __forceinline search declares the cursor BEFORE `last` (retail loads
// first then last, runs the cursor in edx and leaves eax = last on the not-found exit).
// Shape: a linear search over the pairs comparing the ability straight from its argument slot, the
//        not-found iterator equal to end() re-read from the member for the final test.

struct SButtonEntry {                             // pair<long, EHeroAbility>
    long Button;                                  // +0x00
    long Ability;                                 // +0x04
};

struct CButtonMap {                               // CVectorMap<long, EHeroAbility>
    SButtonEntry* first;                          // +0x00
    SButtonEntry* last;                           // +0x04
    SButtonEntry* end_of_storage;                 // +0x08
    SButtonEntry* begin() { return first; }
    SButtonEntry* end() const { return last; }
};

FABLE_FORCEINLINE SButtonEntry* FindAbility(const CButtonMap& map, long ability)
{
    SButtonEntry* it = map.first;
    SButtonEntry* last = map.last;
    for (; it != last; ++it) {
        if (it->Ability == ability)
            return it;
    }
    return last;
}

#define FABLE_RETAIL_CTCINVENTORYABILITIES_GETBUTTONABILITYISSETTO_ONE
#include "engine/EHeroAbility.h"
#include "engine/CTCInventoryAbilities.h"

bool CTCInventoryAbilities::GetButtonAbilityIsSetTo(EHeroAbility ability, long& button) const
{
    SButtonEntry* it = FindAbility((const CButtonMap&)AbilityButtons, ability);
    if (it != ((const CButtonMap&)AbilityButtons).end()) {
        button = it->Button;
        return true;
    }
    button = -1;
    return false;
}
