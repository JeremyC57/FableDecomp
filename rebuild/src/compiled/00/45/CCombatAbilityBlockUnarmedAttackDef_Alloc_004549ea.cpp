// CCombatAbilityBlockUnarmedAttackDef::Alloc() -- the def factory: new CCombatAbilityBlockUnarmedAttackDef (operator new 0x00BFEA1A, 0x58 bytes), then a tail jump to the out-of-line default constructor 0x00453E6A when the block is not null
// Leaf: ?Alloc@CCombatAbilityBlockUnarmedAttackDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004549EA, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCombatAbilityBlockUnarmedAttackDef@@SIPAVCDefClassBase@@XZ;
//   push 0x58 = sizeof(CCombatAbilityBlockUnarmedAttackDef) (retail push; the header asserts no size). Shape: `return new CCombatAbilityBlockUnarmedAttackDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCombatAbilityBlockUnarmedAttackDef::CCombatAbilityBlockUnarmedAttackDef() 0x00453E6A (??0CCombatAbilityBlockUnarmedAttackDef@@QAE@XZ, FableWin.pdb name set only: one PDB; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityBlockUnarmedAttackDef.h"

CDefClassBase* FABLE_FASTCALL CCombatAbilityBlockUnarmedAttackDef::Alloc()
{
    return new CCombatAbilityBlockUnarmedAttackDef;
}