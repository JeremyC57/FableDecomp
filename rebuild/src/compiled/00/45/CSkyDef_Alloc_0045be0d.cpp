// CSkyDef::Alloc() -- the def factory: new CSkyDef (operator new 0x00BFEA1A, 0x80 bytes), then a tail jump to the out-of-line default constructor 0x00455876 when the block is not null
// Leaf: ?Alloc@CSkyDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045BE0D, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSkyDef@@SIPAVCDefClassBase@@XZ;
//   push 0x80 = sizeof(CSkyDef) (retail push; the header asserts no size). Shape: `return new CSkyDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSkyDef::CSkyDef() 0x00455876 (??0CSkyDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSKYDEF_ALLOC
#define FABLE_RETAIL_CSKYDEF_RTTI_DECLS
#define FABLE_RETAIL_CSKYDEF_COPY_DECLS
#define FABLE_RETAIL_CSKYDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSkyDef.h"

CDefClassBase* FABLE_FASTCALL CSkyDef::Alloc()
{
    return new CSkyDef;
}