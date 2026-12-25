// CCombatAbilityFlourishCounterAttackDef::Copy(const CDefClassBase* other) -- copy every member of another CCombatAbilityFlourishCounterAttackDef
// Leaf: ?Copy@CCombatAbilityFlourishCounterAttackDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453ED2.
// Name: slot 19 of the class table 0x012325A4; FableWin.pdb 0x0194D3A0 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYFLOURISHCOUNTERATTACKDEF
#define FABLE_RETAIL_CCOMBATABILITYFLOURISHCOUNTERATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYFLOURISHCOUNTERATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityFlourishCounterAttackDef.h"
#pragma optimize("s", on)

void CCombatAbilityFlourishCounterAttackDef::Copy(const CDefClassBase* other)
{
    const CCombatAbilityFlourishCounterAttackDef& source = *(const CCombatAbilityFlourishCounterAttackDef*)other;
    CDefClassBase::operator=(source);
    CombatAbility = source.CombatAbility;
}
