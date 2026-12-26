// CTrapDef::Alloc() -- the def factory: new CTrapDef (operator new 0x00BFEA1A, 0x64 bytes), then a tail jump to the out-of-line default constructor 0x004E3E2A when the block is not null
// Leaf: ?Alloc@CTrapDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E5CF2, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CTrapDef@@SIPAVCDefClassBase@@XZ;
//   push 0x64 = sizeof(CTrapDef) (header assert). Shape: `return new CTrapDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CTrapDef::CTrapDef() 0x004E3E2A (??0CTrapDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
// R1 (owner 2026-12-06): both PDBs flag the default constructor as compiler-generated, so the class declares none here; VC7.1 writes it in this unit, as retail's own copy 0x004E3E2A, and Alloc jumps to it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CTRAPDEF_ALLOC
#define FABLE_RETAIL_CTRAPDEF_CTOR_DECL
#define FABLE_RETAIL_CTRAPDEF_IMPLICIT_CTOR
#include "fable_string.h"
#include "engine/CTrapDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CTrapDef::Alloc()
{
    return new CTrapDef;
}
