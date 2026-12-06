// CCombatAbilityBlockHeavyWeaponAttackDef::Alloc() -- the def factory: new CCombatAbilityBlockHeavyWeaponAttackDef (operator new 0x00BFEA1A, 0x58 bytes), then a tail jump to the out-of-line default constructor 0x00453E9E when the block is not null
// Leaf: ?Alloc@CCombatAbilityBlockHeavyWeaponAttackDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00454A4E, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCombatAbilityBlockHeavyWeaponAttackDef@@SIPAVCDefClassBase@@XZ;
//   push 0x58 = sizeof(CCombatAbilityBlockHeavyWeaponAttackDef) (retail push; the header asserts no size). Shape: `return new CCombatAbilityBlockHeavyWeaponAttackDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCombatAbilityBlockHeavyWeaponAttackDef::CCombatAbilityBlockHeavyWeaponAttackDef() 0x00453E9E (??0CCombatAbilityBlockHeavyWeaponAttackDef@@QAE@XZ, FableWin.pdb name set only: one PDB; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKHEAVYWEAPONATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKHEAVYWEAPONATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKHEAVYWEAPONATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityBlockHeavyWeaponAttackDef.h"

CDefClassBase* FABLE_FASTCALL CCombatAbilityBlockHeavyWeaponAttackDef::Alloc()
{
    return new CCombatAbilityBlockHeavyWeaponAttackDef;
}