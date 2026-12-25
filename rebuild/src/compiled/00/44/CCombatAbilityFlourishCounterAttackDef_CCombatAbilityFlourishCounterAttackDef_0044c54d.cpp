// CCombatAbilityFlourishCounterAttackDef::CCombatAbilityFlourishCounterAttackDef() -- the attack base for COMBAT_ABILITY_INTERFACE_ATTACK_FLOURISH_COUNTER
// Leaf: ??0CCombatAbilityFlourishCounterAttackDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C54D, 20 bytes.
// Name: FableWin.pdb 0x0194D37A (one PDB). It stores the class table 0x012325A4.
// Class: engine/CCombatAbilityFlourishCounterAttackDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size. The pragma stands behind engine/CSubDefClassBase.h and before the combat ability classes: in Fable.exe their small inline functions are compiled for size, the ones of the bases are not.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYFLOURISHCOUNTERATTACKDEF
#define FABLE_RETAIL_CCOMBATABILITYFLOURISHCOUNTERATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYFLOURISHCOUNTERATTACKDEF_COPY_DECLS
#define FABLE_RETAIL_CCOMBATABILITYFLOURISHCOUNTERATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityFlourishCounterAttackDef.h"

CCombatAbilityFlourishCounterAttackDef::CCombatAbilityFlourishCounterAttackDef()
    : CCombatAbilityAttackBase(COMBAT_ABILITY_INTERFACE_ATTACK_FLOURISH_COUNTER)
{
}
