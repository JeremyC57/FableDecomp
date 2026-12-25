// CCombatAbilityBlockProjectileWeaponAttackDef::Copy(const CDefClassBase* other) -- copy every member of another CCombatAbilityBlockProjectileWeaponAttackDef
// Leaf: ?Copy@CCombatAbilityBlockProjectileWeaponAttackDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461D2C.
// Name: slot 19 of the class table 0x01232FA4; Ego_r.pdb 0x00472BE3, FableWin.pdb 0x0194CEAC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKPROJECTILEWEAPONATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKPROJECTILEWEAPONATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKPROJECTILEWEAPONATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityBlockProjectileWeaponAttackDef.h"
#pragma optimize("s", on)

void CCombatAbilityBlockProjectileWeaponAttackDef::Copy(const CDefClassBase* other)
{
    const CCombatAbilityBlockProjectileWeaponAttackDef& source = *(const CCombatAbilityBlockProjectileWeaponAttackDef*)other;
    CDefClassBase::operator=(source);
    CombatAbility = source.CombatAbility;
}
