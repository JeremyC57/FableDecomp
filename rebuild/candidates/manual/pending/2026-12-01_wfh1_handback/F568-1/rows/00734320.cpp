// CTCCombat::ResetBlockPercentageChance() -- reset the block percentage chance of every blocking ability from the four block
// sub-definitions of the combat type def (unarmed, light weapon, heavy weapon, projectile weapon), one member-template instance each.
// Leaf: ?ResetBlockPercentageChance@CTCCombat@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00734320, length 30 bytes, thiscall: `this` kept in esi, four calls with ecx = this,
// the last one the tail jmp.
// Identity: Ego_r.pdb 0x0074B8B0 / FableWin.pdb 0x02503EC0 ?ResetBlockPercentageChance@CTCCombat@@QAEXXZ (public). The callees are the
// member-template instances ??$ResetBlockPercentageChance@V<T>@@@CTCCombat@@QAEXXZ (both PDB name sets) at 0x00739030 (Unarmed),
// 0x00739140 (LightWeapon), 0x00739250 (HeavyWeapon), 0x00739360 (ProjectileWeapon), the landed selves of those rows.
// wfh1 WH1A port (F568-1): engine/CTCCombat.h retail branch with the FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE opt-in in place of
//   the made-up free stand-in ?Dest_val_allocator@@YIXPAX@Z and its extern "C" __fastcall callee stubs (@sub_A_00739030@4 ... @sub_D@4).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"
class CCombatAbilityBlockUnarmedAttackDef;
class CCombatAbilityBlockLightWeaponAttackDef;
class CCombatAbilityBlockHeavyWeaponAttackDef;
class CCombatAbilityBlockProjectileWeaponAttackDef;
void CTCCombat::ResetBlockPercentageChance()
{
    ResetBlockPercentageChance<CCombatAbilityBlockUnarmedAttackDef>();
    ResetBlockPercentageChance<CCombatAbilityBlockLightWeaponAttackDef>();
    ResetBlockPercentageChance<CCombatAbilityBlockHeavyWeaponAttackDef>();
    ResetBlockPercentageChance<CCombatAbilityBlockProjectileWeaponAttackDef>();
}
