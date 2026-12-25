// CCombatAbilityBlockLightWeaponAttackDef::Copy(const CDefClassBase* other) -- copy every member of another CCombatAbilityBlockLightWeaponAttackDef
// Leaf: ?Copy@CCombatAbilityBlockLightWeaponAttackDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461B98.
// Name: slot 19 of the class table 0x01232ED4; FableWin.pdb 0x0194CC5E (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityBlockLightWeaponAttackDef.h"
#pragma optimize("s", on)

void CCombatAbilityBlockLightWeaponAttackDef::Copy(const CDefClassBase* other)
{
    const CCombatAbilityBlockLightWeaponAttackDef& source = *(const CCombatAbilityBlockLightWeaponAttackDef*)other;
    CDefClassBase::operator=(source);
    CombatAbility = source.CombatAbility;
}
