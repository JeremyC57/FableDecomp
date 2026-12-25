// public: virtual unsigned long __thiscall CCombatAbilityBlockUnarmedAttackDef::GetSizeofClass(void)
// Leaf: ?GetSizeofClass@CCombatAbilityBlockUnarmedAttackDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453E80.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityBlockUnarmedAttackDef.h"

unsigned long CCombatAbilityBlockUnarmedAttackDef::GetSizeofClass()
{
    return 0x58;
}
