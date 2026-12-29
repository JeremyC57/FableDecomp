// CTCInventoryAbilities::GetSpecialAbilityPDefSetToButton(long button) const -- the def of the special ability on a quick-access button, a null pointer for a free button
// Leaf: ?GetSpecialAbilityPDefSetToButton@CTCInventoryAbilities@@QBE?AV?$CDefPointer@$$CBVCHeroAbilityDef@@@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EE365, 78 bytes, `ret 8` (hidden CDefPointer result); size-optimised TU with a frame pointer. Caller: 0x00652AEB.
// Callees: CVectorMap<long, EHeroAbility, ..>::LowerBound(const long&) const 0x005F7F89, GetAbilityPDef 0x005EDFD9.
// Shape: CVectorMap::Find is expanded; the result of GetAbilityPDef goes straight into the hidden result.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#define FABLE_RETAIL_CTCINVENTORYABILITIES_SPECIALBUTTONS
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#include "fable_string.h"
#include "engine/CHeroAbilityDef.h"
#include "engine/CTCInventoryAbilities.h"
CDefPointer<const CHeroAbilityDef> CTCInventoryAbilities::GetSpecialAbilityPDefSetToButton(long button) const
{
    const std::pair<long, EHeroAbility>* it = AbilityButtons.Find(button);
    if (it != AbilityButtons.end())
        return GetAbilityPDef(it->second);
    return CDefPointer<const CHeroAbilityDef>();
}
