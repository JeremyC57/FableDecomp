// CSpecialAbilitiesDivineWrathDef::Alloc() -- the def factory: new CSpecialAbilitiesDivineWrathDef (operator new 0x00BFEA1A, 0xFC bytes), then a tail jump to the out-of-line default constructor 0x00458033 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesDivineWrathDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004608A8, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesDivineWrathDef@@SIPAVCDefClassBase@@XZ;
//   push 0xFC = sizeof(CSpecialAbilitiesDivineWrathDef) (retail push; the header asserts no size). Shape: `return new CSpecialAbilitiesDivineWrathDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesDivineWrathDef::CSpecialAbilitiesDivineWrathDef() 0x00458033 (??0CSpecialAbilitiesDivineWrathDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESDIVINEWRATHDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESDIVINEWRATHDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSpecialAbilitiesDivineWrathDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesDivineWrathDef::Alloc()
{
    return new CSpecialAbilitiesDivineWrathDef;
}