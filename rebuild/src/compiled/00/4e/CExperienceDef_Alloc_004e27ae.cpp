// CExperienceDef::Alloc() -- the def factory: new CExperienceDef (operator new 0x00BFEA1A, 0x50 bytes), then a tail jump to the out-of-line default constructor 0x004E0860 when the block is not null
// Leaf: ?Alloc@CExperienceDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E27AE, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CExperienceDef@@SIPAVCDefClassBase@@XZ;
//   push 0x50 = sizeof(CExperienceDef) (header assert). Shape: `return new CExperienceDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CExperienceDef::CExperienceDef() 0x004E0860 (??0CExperienceDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CEXPERIENCEDEF_PASS22
#define FABLE_RETAIL_CEXPERIENCEDEF_ALLOC
#define FABLE_RETAIL_CEXPERIENCEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CExperienceDef.h"

CDefClassBase* FABLE_FASTCALL CExperienceDef::Alloc()
{
    return new CExperienceDef;
}