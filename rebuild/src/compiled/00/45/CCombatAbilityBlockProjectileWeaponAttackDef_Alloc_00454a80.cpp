// CCombatAbilityBlockProjectileWeaponAttackDef::Alloc() -- the def factory: new CCombatAbilityBlockProjectileWeaponAttackDef (operator new 0x00BFEA1A, 0x58 bytes), then a tail jump to the out-of-line default constructor 0x00453EB8 when the block is not null
// Leaf: ?Alloc@CCombatAbilityBlockProjectileWeaponAttackDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00454A80, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCombatAbilityBlockProjectileWeaponAttackDef@@SIPAVCDefClassBase@@XZ;
//   push 0x58 = sizeof(CCombatAbilityBlockProjectileWeaponAttackDef) (retail push; the header asserts no size). Shape: `return new CCombatAbilityBlockProjectileWeaponAttackDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCombatAbilityBlockProjectileWeaponAttackDef::CCombatAbilityBlockProjectileWeaponAttackDef() 0x00453EB8 (??0CCombatAbilityBlockProjectileWeaponAttackDef@@QAE@XZ, FableWin.pdb name set only: one PDB; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKPROJECTILEWEAPONATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKPROJECTILEWEAPONATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKPROJECTILEWEAPONATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityBlockProjectileWeaponAttackDef.h"

CDefClassBase* FABLE_FASTCALL CCombatAbilityBlockProjectileWeaponAttackDef::Alloc()
{
    return new CCombatAbilityBlockProjectileWeaponAttackDef;
}