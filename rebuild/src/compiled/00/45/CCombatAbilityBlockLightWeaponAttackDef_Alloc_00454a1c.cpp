// CCombatAbilityBlockLightWeaponAttackDef::Alloc() -- the def factory: new CCombatAbilityBlockLightWeaponAttackDef (operator new 0x00BFEA1A, 0x58 bytes), then a tail jump to the out-of-line default constructor 0x00453E84 when the block is not null
// Leaf: ?Alloc@CCombatAbilityBlockLightWeaponAttackDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00454A1C, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCombatAbilityBlockLightWeaponAttackDef@@SIPAVCDefClassBase@@XZ;
//   push 0x58 = sizeof(CCombatAbilityBlockLightWeaponAttackDef) (retail push; the header asserts no size). Shape: `return new CCombatAbilityBlockLightWeaponAttackDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCombatAbilityBlockLightWeaponAttackDef::CCombatAbilityBlockLightWeaponAttackDef() 0x00453E84 (??0CCombatAbilityBlockLightWeaponAttackDef@@QAE@XZ, FableWin.pdb name set only: one PDB; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityBlockLightWeaponAttackDef.h"

CDefClassBase* FABLE_FASTCALL CCombatAbilityBlockLightWeaponAttackDef::Alloc()
{
    return new CCombatAbilityBlockLightWeaponAttackDef;
}