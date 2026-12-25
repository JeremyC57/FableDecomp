// CMeleeCombatAbilityDef::Copy(const CDefClassBase* other) -- copy every member of another CMeleeCombatAbilityDef
// Leaf: ?Copy@CMeleeCombatAbilityDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046244C.
// Name: slot 19 of the class table 0x01234D5C; Ego_r.pdb 0x0047CA11, FableWin.pdb 0x0191B061.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CMELEECOMBATABILITYDEF_ALLOC
#define FABLE_RETAIL_CMELEECOMBATABILITYDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CMeleeCombatAbilityDef.h"
#pragma optimize("s", on)

void CMeleeCombatAbilityDef::Copy(const CDefClassBase* other)
{
    *this = *(const CMeleeCombatAbilityDef*)other;
}
