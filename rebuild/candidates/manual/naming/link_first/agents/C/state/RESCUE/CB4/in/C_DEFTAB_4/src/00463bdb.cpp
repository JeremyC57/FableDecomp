// CCombatAbilityBlockUnarmedAttackDef::Copy(const CDefClassBase* other) -- copy every member of another CCombatAbilityBlockUnarmedAttackDef
// Leaf: ?Copy@CCombatAbilityBlockUnarmedAttackDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00463BDB.
// Name: slot 19 of the class table 0x01232E6C; FableWin.pdb 0x0194CA35 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityBlockUnarmedAttackDef.h"
#pragma optimize("s", on)

void CCombatAbilityBlockUnarmedAttackDef::Copy(const CDefClassBase* other)
{
    const CCombatAbilityBlockUnarmedAttackDef& source = *(const CCombatAbilityBlockUnarmedAttackDef*)other;
    CDefClassBase::operator=(source);
    CombatAbility = source.CombatAbility;
}
