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
// wfh2 WH2C (RWH1A-1's _BODY route): the TU also sees the member template's body (FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE_BODY),
//   so it instantiates the four instances itself, as the retail TU did; with an undefined instance VC7.1 emitted
//   `/alternatename:??$ResetBlockPercentageChance@V<T>@@@CTCCombat@@QAEXXZ=?ResetBlockPercentageChance@CTCCombat@@QAEXXZ` (RWH1A-1).
//   The instances call GetSubDef<T> out of line (the shared body, FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, with each T's inline
//   StatGetTypeName) and the CombatAbilities tree's lower_bound out of line (FABLE_RETAIL_STLP_TREE_LOWER_BOUND_NOINLINE, retail
//   0x00738D10); a declaration-only GetSubDef<T> also gains an /alternatename line per T, and an opaque callee makes VC7.1 reload the
//   def and the iterator from their frame slots (retail keeps them in ebp / esi).
// wfh3 WH3D (RWH2C-1's authorised probe): the row also selects the repo's 0x004292C0 size-owner _Rb_global<bool>::_M_increment block
//   (FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27, stlport/fable_map.h, optimize("s") explicit specialization), so the pick-any
//   _M_increment copy this TU emits is the 44-byte owner body at 0x004292C0. The row carries no optimize pragma of its own.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // ~CDefPointer<CDefClassBase> / Release copies = owners 0x0048550C / 0x00485033
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED   // no erase(key) call in this row: no copy of erase(first, last)
#define FABLE_RETAIL_STLP_TREE_LOWER_BOUND_NOINLINE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKHEAVYWEAPONATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKPROJECTILEWEAPONATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_ISTOBLOCK_MUTABLE_ITERATOR_OWNER_PASS30
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATTYPE
#define FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE
#define FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE_BODY
#include "fable_string.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CCombatAbilityBlockUnarmedAttackDef.h"
#include "engine/CCombatAbilityBlockLightWeaponAttackDef.h"
#include "engine/CCombatAbilityBlockHeavyWeaponAttackDef.h"
#include "engine/CCombatAbilityBlockProjectileWeaponAttackDef.h"
void CTCCombat::ResetBlockPercentageChance()
{
    ResetBlockPercentageChance<CCombatAbilityBlockUnarmedAttackDef>();
    ResetBlockPercentageChance<CCombatAbilityBlockLightWeaponAttackDef>();
    ResetBlockPercentageChance<CCombatAbilityBlockHeavyWeaponAttackDef>();
    ResetBlockPercentageChance<CCombatAbilityBlockProjectileWeaponAttackDef>();
}
