// CCombatAbilityBlockCounterAttackDef::Copy(const CDefClassBase* other) -- copy every member of another CCombatAbilityBlockCounterAttackDef
// Leaf: ?Copy@CCombatAbilityBlockCounterAttackDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00454AB2.
// Name: slot 19 of the class table 0x0123253C; Ego_r.pdb 0x00458B93, FableWin.pdb 0x0194D1FB.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKCOUNTERATTACKDEF
#define FABLE_RETAIL_CCOMBATABILITYBLOCKCOUNTERATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKCOUNTERATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityBlockCounterAttackDef.h"
#pragma optimize("s", on)

void CCombatAbilityBlockCounterAttackDef::Copy(const CDefClassBase* other)
{
    const CCombatAbilityBlockCounterAttackDef& source = *(const CCombatAbilityBlockCounterAttackDef*)other;
    CDefClassBase::operator=(source);
    CombatAbility = source.CombatAbility;
}
