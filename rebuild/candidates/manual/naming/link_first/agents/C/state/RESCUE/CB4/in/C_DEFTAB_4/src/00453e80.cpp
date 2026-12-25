// CCombatAbilityBlockUnarmedAttackDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CCombatAbilityBlockUnarmedAttackDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453E80.
// Name: slot 20 of the class table 0x01232E6C; FableWin.pdb 0x0194CA50 (one PDB).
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

unsigned long CCombatAbilityBlockUnarmedAttackDef::GetSizeofClass()
{
    return sizeof(CCombatAbilityBlockUnarmedAttackDef);
}
