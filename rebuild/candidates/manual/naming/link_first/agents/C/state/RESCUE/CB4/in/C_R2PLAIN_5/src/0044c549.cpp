// Leaf: ?GetSizeofClass@CCombatAbilityBlockCounterAttackDef@@UAEKXZ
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
#pragma optimize("s",on)

#include "engine/CCombatAbilityBlockCounterAttackDef.h"  // retyped onto the PDB layout; byte parity re-verified
unsigned long CCombatAbilityBlockCounterAttackDef::GetSizeofClass()
{
    (void)this;
    return 0x48;
}
