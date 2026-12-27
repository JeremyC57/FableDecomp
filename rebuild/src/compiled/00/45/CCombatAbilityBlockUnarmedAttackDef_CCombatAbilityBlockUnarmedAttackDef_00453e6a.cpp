// CCombatAbilityBlockUnarmedAttackDef::CCombatAbilityBlockUnarmedAttackDef() -- the block-def base built for interface type 1 and weapon class 0, then this class's vtable
// Leaf: ??0CCombatAbilityBlockUnarmedAttackDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453E6A, 22 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x01232E6C (RTTI .?AVCCombatAbilityBlockUnarmedAttackDef@@ : CCombatAbilityBlockDefBase ...); FableWin.pdb and Ego_d.pdb ??0CCombatAbilityBlockUnarmedAttackDef@@QAE@XZ;
//   the four block attack defs sit in a row (0x00453E6A..0x00453EB8) right after their landed base constructor.
// Callees: CCombatAbilityBlockDefBase::CCombatAbilityBlockDefBase(ECombatAbilityInterfaceType, EWeaponClass) 0x00453E2D.
// Shape (family K093, representative 0x00453E6A): the two constants pushed right to left, the base call, the vtable store.
// Model: the shared engine/CCombatAbilityBlockUnarmedAttackDef.h; its class table 0x01232E6C is right in every slot.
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
#include "engine/CDefString.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CCombatAbilityBlockUnarmedAttackDef.h"

CCombatAbilityBlockUnarmedAttackDef::CCombatAbilityBlockUnarmedAttackDef()
    : CCombatAbilityBlockDefBase(COMBAT_ABILITY_INTERFACE_BLOCK_UNARMED_MELEE_ATTACK, WC_UNARMED)
{
}
