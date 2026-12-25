// CCombatAbilityBlockCounterAttackDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CCombatAbilityBlockCounterAttackDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C549.
// Name: slot 20 of the class table 0x0123253C; FableWin.pdb 0x0194D216 (one PDB).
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

unsigned long CCombatAbilityBlockCounterAttackDef::GetSizeofClass()
{
    return sizeof(CCombatAbilityBlockCounterAttackDef);
}
