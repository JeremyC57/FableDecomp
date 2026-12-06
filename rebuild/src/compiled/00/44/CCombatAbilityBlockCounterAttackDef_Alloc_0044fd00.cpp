// CCombatAbilityBlockCounterAttackDef::Alloc() -- the def factory: new CCombatAbilityBlockCounterAttackDef (operator new 0x00BFEA1A, 0x48 bytes), then a tail jump to the out-of-line default constructor 0x0044C535 when the block is not null
// Leaf: ?Alloc@CCombatAbilityBlockCounterAttackDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044FD00, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCombatAbilityBlockCounterAttackDef@@SIPAVCDefClassBase@@XZ;
//   push 0x48 = sizeof(CCombatAbilityBlockCounterAttackDef) (header assert). Shape: `return new CCombatAbilityBlockCounterAttackDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCombatAbilityBlockCounterAttackDef::CCombatAbilityBlockCounterAttackDef() 0x0044C535 (??0CCombatAbilityBlockCounterAttackDef@@QAE@XZ, FableWin.pdb name set only: one PDB; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKCOUNTERATTACKDEF
#define FABLE_RETAIL_CCOMBATABILITYBLOCKCOUNTERATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKCOUNTERATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityBlockCounterAttackDef.h"

CDefClassBase* FABLE_FASTCALL CCombatAbilityBlockCounterAttackDef::Alloc()
{
    return new CCombatAbilityBlockCounterAttackDef;
}