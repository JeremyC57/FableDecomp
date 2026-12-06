// CCombatAbilityUseProjectileWeaponDef::Alloc() -- the def factory: new CCombatAbilityUseProjectileWeaponDef (operator new 0x00BFEA1A, 0x48 bytes), then a tail jump to the out-of-line default constructor 0x0044C59D when the block is not null
// Leaf: ?Alloc@CCombatAbilityUseProjectileWeaponDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044FDFC, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCombatAbilityUseProjectileWeaponDef@@SIPAVCDefClassBase@@XZ;
//   push 0x48 = sizeof(CCombatAbilityUseProjectileWeaponDef) (retail push; the header asserts no size). Shape: `return new CCombatAbilityUseProjectileWeaponDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCombatAbilityUseProjectileWeaponDef::CCombatAbilityUseProjectileWeaponDef() 0x0044C59D (??0CCombatAbilityUseProjectileWeaponDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYPROJECTILEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_COPY_DECLS
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityUseProjectileWeaponDef.h"

CDefClassBase* FABLE_FASTCALL CCombatAbilityUseProjectileWeaponDef::Alloc()
{
    return new CCombatAbilityUseProjectileWeaponDef;
}