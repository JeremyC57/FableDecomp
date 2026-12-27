// CCombatAbilityBlockUnarmedAttackDef::GetSizeofClass() -- 0x58
// Leaf: ?GetSizeofClass@CCombatAbilityBlockUnarmedAttackDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453E80, 4 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Slot 20 of the class table of the class.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_COMPGEN_DTOR
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_CTOR
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_ASSIGN
#include "engine/CDefString.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CCombatAbilityBlockUnarmedAttackDef.h"

unsigned long CCombatAbilityBlockUnarmedAttackDef::GetSizeofClass()
{
    return sizeof(CCombatAbilityBlockUnarmedAttackDef);
}
