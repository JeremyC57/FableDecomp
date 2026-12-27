// CCombatAbilityBlockLightWeaponAttackDef::GetSizeofClass() -- 0x58
// Leaf: ?GetSizeofClass@CCombatAbilityBlockLightWeaponAttackDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453E9A, 4 bytes.
// Name: Ego_r.pdb and FableWin.pdb. Slot 20 of the class table of the class.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_COMPGEN_DTOR
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_CTOR
#define FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_ASSIGN
#include "engine/CDefString.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CCombatAbilityBlockLightWeaponAttackDef.h"

unsigned long CCombatAbilityBlockLightWeaponAttackDef::GetSizeofClass()
{
    return sizeof(CCombatAbilityBlockLightWeaponAttackDef);
}
