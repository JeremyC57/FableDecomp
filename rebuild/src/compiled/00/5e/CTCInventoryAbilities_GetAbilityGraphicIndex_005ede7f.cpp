// Leaf: ?GetAbilityGraphicIndex@CTCInventoryAbilities@@QBEJW4EHeroAbility@@@Z
// CTCInventoryAbilities::GetAbilityGraphicIndex(EHeroAbility ability) const -- the graphic index (+0x44) of the ability's def
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EDE7F (`mov eax,[ecx+160h] ; mov ecx,[esp+4] ; mov eax,[eax+ecx*8+4] ; mov eax,[eax+44h] ; ret 4`). Name: Ego_r.pdb and FableWin.pdb.
// Layout: engine/CTCInventoryAbilities.h: Abilities +0x160 is vector<pair<long, CDefPointer<const CHeroAbilityDef> > >, as in GetAbilityLevel 0x005EDE93.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CHeroAbilityDef.h"

long CTCInventoryAbilities::GetAbilityGraphicIndex(EHeroAbility ability) const
{
    return Abilities[ability].second->IconGraphicIndex;
}
