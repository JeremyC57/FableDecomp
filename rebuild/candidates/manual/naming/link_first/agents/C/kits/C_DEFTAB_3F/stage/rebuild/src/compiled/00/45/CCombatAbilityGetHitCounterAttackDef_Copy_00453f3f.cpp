// CCombatAbilityGetHitCounterAttackDef::Copy(const CDefClassBase* other) -- copy every member of another CCombatAbilityGetHitCounterAttackDef
// Leaf: ?Copy@CCombatAbilityGetHitCounterAttackDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453F3F.
// Name: slot 19 of the class table; FableWin.pdb (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYGETHITCOUNTERATTACKDEF
#define FABLE_RETAIL_CCOMBATABILITYGETHITCOUNTERATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYGETHITCOUNTERATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityGetHitCounterAttackDef.h"
#pragma optimize("s", on)

void CCombatAbilityGetHitCounterAttackDef::Copy(const CDefClassBase* other)
{
    const CCombatAbilityGetHitCounterAttackDef& source = *(const CCombatAbilityGetHitCounterAttackDef*)other;
    CDefClassBase::operator=(source);
    CombatAbility = source.CombatAbility;
}
