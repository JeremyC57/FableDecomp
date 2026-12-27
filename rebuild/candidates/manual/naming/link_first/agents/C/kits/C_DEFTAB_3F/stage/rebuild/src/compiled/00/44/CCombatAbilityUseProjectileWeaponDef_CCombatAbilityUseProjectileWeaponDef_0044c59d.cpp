// CCombatAbilityUseProjectileWeaponDef::CCombatAbilityUseProjectileWeaponDef() -- the definition base, then the projectile attack data for COMBAT_ABILITY_INTERFACE_ATTACK_PROJECTILE
// Leaf: ??0CCombatAbilityUseProjectileWeaponDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C59D, 28 bytes.
// Name: Ego_r.pdb 0x00451F10, FableWin.pdb 0x0194D898. It stores the class table 0x012326DC.
// Class: engine/CCombatAbilityUseProjectileWeaponDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size. The pragma stands behind engine/CSubDefClassBase.h and before the combat ability classes: in Fable.exe their small inline functions are compiled for size, the ones of the bases are not.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYPROJECTILEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_COPY_DECLS
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityUseProjectileWeaponDef.h"

CCombatAbilityUseProjectileWeaponDef::CCombatAbilityUseProjectileWeaponDef()
    : CombatAbility(COMBAT_ABILITY_INTERFACE_ATTACK_PROJECTILE)
{
}
