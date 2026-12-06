// CCombatAbilityGetHitCounterAttackDef::Alloc() -- the def factory: new CCombatAbilityGetHitCounterAttackDef (operator new 0x00BFEA1A, 0x48 bytes), then a tail jump to the out-of-line default constructor 0x0044C565 when the block is not null
// Leaf: ?Alloc@CCombatAbilityGetHitCounterAttackDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044FD7E, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCombatAbilityGetHitCounterAttackDef@@SIPAVCDefClassBase@@XZ;
//   push 0x48 = sizeof(CCombatAbilityGetHitCounterAttackDef) (retail push; the header asserts no size). Shape: `return new CCombatAbilityGetHitCounterAttackDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCombatAbilityGetHitCounterAttackDef::CCombatAbilityGetHitCounterAttackDef() 0x0044C565 (??0CCombatAbilityGetHitCounterAttackDef@@QAE@XZ, FableWin.pdb name set only: one PDB; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYGETHITCOUNTERATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYGETHITCOUNTERATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityGetHitCounterAttackDef.h"

CDefClassBase* FABLE_FASTCALL CCombatAbilityGetHitCounterAttackDef::Alloc()
{
    return new CCombatAbilityGetHitCounterAttackDef;
}