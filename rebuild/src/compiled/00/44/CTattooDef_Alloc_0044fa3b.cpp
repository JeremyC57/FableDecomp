// CTattooDef::Alloc() -- the def factory: new CTattooDef (operator new 0x00BFEA1A, 0x60 bytes), then a tail jump to the out-of-line default constructor 0x0044C3AA when the block is not null
// Leaf: ?Alloc@CTattooDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044FA3B, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CTattooDef@@SIPAVCDefClassBase@@XZ;
//   push 0x60 = sizeof(CTattooDef) (header assert). Shape: `return new CTattooDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CTattooDef::CTattooDef() 0x0044C3AA (??0CTattooDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_CTATTOODEF_ALLOC
#define FABLE_RETAIL_CTATTOODEF_RTTI_DECLS
#define FABLE_RETAIL_CTATTOODEF_COPY_DECLS
#define FABLE_RETAIL_CTATTOODEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CTattooDef.h"

CDefClassBase* FABLE_FASTCALL CTattooDef::Alloc()
{
    return new CTattooDef;
}