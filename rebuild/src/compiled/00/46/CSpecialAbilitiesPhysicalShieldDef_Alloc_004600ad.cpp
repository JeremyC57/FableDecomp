// CSpecialAbilitiesPhysicalShieldDef::Alloc() -- the def factory: new CSpecialAbilitiesPhysicalShieldDef (operator new 0x00BFEA1A, 0x148 bytes), then a tail jump to the out-of-line default constructor 0x00457776 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesPhysicalShieldDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004600AD, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesPhysicalShieldDef@@SIPAVCDefClassBase@@XZ;
//   push 0x148 = sizeof(CSpecialAbilitiesPhysicalShieldDef) (header assert). Shape: `return new CSpecialAbilitiesPhysicalShieldDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesPhysicalShieldDef::CSpecialAbilitiesPhysicalShieldDef() 0x00457776 (??0CSpecialAbilitiesPhysicalShieldDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PHYSICAL_SHIELD_EFFECT_PASS26
#define FABLE_RETAIL_CSPECIALABILITIESPHYSICALSHIELDDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESPHYSICALSHIELDDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSpecialAbilitiesPhysicalShieldDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesPhysicalShieldDef::Alloc()
{
    return new CSpecialAbilitiesPhysicalShieldDef;
}