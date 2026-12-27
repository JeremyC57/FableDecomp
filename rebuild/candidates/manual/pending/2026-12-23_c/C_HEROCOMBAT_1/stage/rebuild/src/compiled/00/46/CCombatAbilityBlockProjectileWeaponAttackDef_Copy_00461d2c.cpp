// CCombatAbilityBlockProjectileWeaponAttackDef::Copy(const CDefClassBase*) -- the implicit copy assignment of the whole def
// Leaf: ?Copy@CCombatAbilityBlockProjectileWeaponAttackDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461D2C.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_COMPGEN_DTOR
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_CTOR
#define FABLE_RETAIL_CCOMBATABILITYBLOCKPROJECTILEWEAPONATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKPROJECTILEWEAPONATTACKDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_ASSIGN
#include "engine/CDefString.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CCombatAbilityBlockProjectileWeaponAttackDef.h"

#pragma optimize("", on)   // the member function itself is compiled for speed: both base assignments stand in line
void CCombatAbilityBlockProjectileWeaponAttackDef::Copy(const CDefClassBase* other)
{
    *this = static_cast<const CCombatAbilityBlockProjectileWeaponAttackDef&>(*other);
}
