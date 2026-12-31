// CTCInventoryAbilities::AddAbilityToCorrectList(EHeroAbility, vector<CCharString>&, vector<CCharString>&) const -- adds the ability's inventory thing name to the first list when the hero has the ability (level >= 0), else to the second
// Leaf: ?AddAbilityToCorrectList@CTCInventoryAbilities@@ABEXW4EHeroAbility@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@1@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EEFB7, length 59 bytes; frame-pointer size TU.
// Name: Ego_r.pdb / FableWin.pdb (private, const). Caller: OpenInventory 0x005F05E5.
// Callees: GetAbilityInventoryThingName(EHeroAbility) const 0x005EDD04 (CCharString by value through the hidden pointer, homed in the dead `ability` slot [ebp+8]),
//          std::vector<CCharString>::push_back(const CCharString&) 0x0044BFF0, CCharString::~CCharString 0x0099EAE0.
// Shape: one GetAbilityInventoryThingName call per arm; the push_back and the temporary's destructor are merged after the join.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ADDABILITYTOCORRECTLIST
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace std { template<> void vector<CCharString>::push_back(const CCharString&); }   // 0x0044BFF0, out of line
#include "engine/CTCInventoryAbilities.h"
void CTCInventoryAbilities::AddAbilityToCorrectList(EHeroAbility ability, std::vector<CCharString>& owned, std::vector<CCharString>& notOwned) const
{
    if (Abilities[ability].first >= 0)
        owned.push_back(GetAbilityInventoryThingName(ability));
    else
        notOwned.push_back(GetAbilityInventoryThingName(ability));
}
#pragma optimize("y", on)   // the state at the end of the unit is the one VC7.1 compiles the template instances with
