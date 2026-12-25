// CCombatAbilityBlockHeavyWeaponAttackDef::Copy(const CDefClassBase* other) -- copy every member of another CCombatAbilityBlockHeavyWeaponAttackDef
// Leaf: ?Copy@CCombatAbilityBlockHeavyWeaponAttackDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461D0D.
// Name: slot 19 of the class table 0x01232F3C; FableWin.pdb 0x0194CD85 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKHEAVYWEAPONATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKHEAVYWEAPONATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKHEAVYWEAPONATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityBlockHeavyWeaponAttackDef.h"
#pragma optimize("s", on)

void CCombatAbilityBlockHeavyWeaponAttackDef::Copy(const CDefClassBase* other)
{
    const CCombatAbilityBlockHeavyWeaponAttackDef& source = *(const CCombatAbilityBlockHeavyWeaponAttackDef*)other;
    CDefClassBase::operator=(source);
    CombatAbility = source.CombatAbility;
}
