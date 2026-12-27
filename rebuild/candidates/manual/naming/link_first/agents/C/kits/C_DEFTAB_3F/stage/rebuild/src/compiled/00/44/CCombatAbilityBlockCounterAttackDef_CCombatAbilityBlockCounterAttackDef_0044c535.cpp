// CCombatAbilityBlockCounterAttackDef::CCombatAbilityBlockCounterAttackDef() -- the attack base for COMBAT_ABILITY_INTERFACE_ATTACK_BLOCK_COUNTER
// Leaf: ??0CCombatAbilityBlockCounterAttackDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C535, 20 bytes.
// Name: FableWin.pdb 0x0194CFAA (one PDB). It stores the class table 0x0123253C.
// Class: engine/CCombatAbilityBlockCounterAttackDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size. The pragma stands behind engine/CSubDefClassBase.h and before the combat ability classes: in Fable.exe their small inline functions are compiled for size, the ones of the bases are not.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKCOUNTERATTACKDEF
#define FABLE_RETAIL_CCOMBATABILITYBLOCKCOUNTERATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKCOUNTERATTACKDEF_COPY_DECLS
#define FABLE_RETAIL_CCOMBATABILITYBLOCKCOUNTERATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityBlockCounterAttackDef.h"

CCombatAbilityBlockCounterAttackDef::CCombatAbilityBlockCounterAttackDef()
    : CCombatAbilityAttackBase(COMBAT_ABILITY_INTERFACE_ATTACK_BLOCK_COUNTER)
{
}
