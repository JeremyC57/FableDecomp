// CCombatAbilityStrafeDef::Alloc() -- the def factory: new CCombatAbilityStrafeDef (operator new 0x00BFEA1A, 0x44 bytes), then a tail jump to the out-of-line default constructor 0x0044C57D when the block is not null
// Leaf: ?Alloc@CCombatAbilityStrafeDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044FDBD, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCombatAbilityStrafeDef@@SIPAVCDefClassBase@@XZ;
//   push 0x44 = sizeof(CCombatAbilityStrafeDef) (header assert). Shape: `return new CCombatAbilityStrafeDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCombatAbilityStrafeDef::CCombatAbilityStrafeDef() 0x0044C57D (??0CCombatAbilityStrafeDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYSTRAFINGDATA
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_COPY_DECLS
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityStrafeDef.h"

CDefClassBase* FABLE_FASTCALL CCombatAbilityStrafeDef::Alloc()
{
    return new CCombatAbilityStrafeDef;
}