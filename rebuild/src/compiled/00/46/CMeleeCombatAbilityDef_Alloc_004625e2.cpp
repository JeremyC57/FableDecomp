// CMeleeCombatAbilityDef::Alloc() -- the def factory: new CMeleeCombatAbilityDef (operator new 0x00BFEA1A, 0x7C bytes), then a tail jump to the out-of-line default constructor 0x00458C19 when the block is not null
// Leaf: ?Alloc@CMeleeCombatAbilityDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004625E2, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CMeleeCombatAbilityDef@@SIPAVCDefClassBase@@XZ;
//   push 0x7C = sizeof(CMeleeCombatAbilityDef) (header assert). Shape: `return new CMeleeCombatAbilityDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CMeleeCombatAbilityDef::CMeleeCombatAbilityDef() 0x00458C19 (??0CMeleeCombatAbilityDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CMELEECOMBATABILITYDEF_ALLOC
#define FABLE_RETAIL_CMELEECOMBATABILITYDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CMeleeCombatAbilityDef.h"

CDefClassBase* FABLE_FASTCALL CMeleeCombatAbilityDef::Alloc()
{
    return new CMeleeCombatAbilityDef;
}