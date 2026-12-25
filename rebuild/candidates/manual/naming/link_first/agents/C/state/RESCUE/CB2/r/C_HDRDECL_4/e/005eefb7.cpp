// CTCInventoryAbilities::AddAbilityToCorrectList(EHeroAbility, vector<CCharString>&, vector<CCharString>&) const -- adds the ability's inventory thing name to the first list when the hero has the ability (level >= 0), else to the second
// Leaf: ?AddAbilityToCorrectList@CTCInventoryAbilities@@ABEXW4EHeroAbility@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@1@Z
#pragma optimize("y", off)
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EEFB7, length 59 bytes.
// Callees: CTCInventoryAbilities::GetAbilityInventoryThingName(EHeroAbility) @ 0x005EDD04 (CCharString by value
//          through the hidden pointer, homed in the dead `ability` slot [ebp+8]),
//          std::vector<CCharString>::push_back(const CCharString&) @ 0x0044BFF0, CCharString::~CCharString @ 0x0099EAE0.
// Pragmas: frame-pointer size TU (`optimize("y", off)` + `("s", on)`).
// Layout: Abilities (vector<pair<long level, CDefPointer<const CHeroAbilityDef> > >, 8-byte entries) is at +0x160.
// Shape: an if/else whose two arms are the same call on different lists: VC hoists the argument pushes above
//        the branch, keeps one GetAbilityInventoryThingName call per arm, loads each arm's list into ecx and
//        merges the push_back and the temporary's destructor after the join.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ADDABILITYTOCORRECTLIST
#include "fable_string.h"
#include "engine/CTCInventoryAbilities.h"

void CTCInventoryAbilities::AddAbilityToCorrectList(EHeroAbility ability, std::vector<CCharString>& owned, std::vector<CCharString>& notOwned) const
{
    if (Abilities[ability].first >= 0)
        owned.push_back(GetAbilityInventoryThingName(ability));
    else
        notOwned.push_back(GetAbilityInventoryThingName(ability));
}
