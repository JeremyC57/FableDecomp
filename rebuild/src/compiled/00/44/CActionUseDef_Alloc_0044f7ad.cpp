// CActionUseDef::Alloc() -- the def factory: new CActionUseDef (operator new 0x00BFEA1A, 0x34 bytes), then a tail jump to the out-of-line default constructor 0x0044C253 when the block is not null
// Leaf: ?Alloc@CActionUseDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044F7AD, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CActionUseDef@@SIPAVCDefClassBase@@XZ;
//   push 0x34 = sizeof(CActionUseDef) (header assert). Shape: `return new CActionUseDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CActionUseDef::CActionUseDef() 0x0044C253 (??0CActionUseDef@@QAE@XZ, FableWin.pdb name set only: one PDB; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CACTIONUSEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CACTIONUSEDEF_ALLOC
#define FABLE_RETAIL_CACTIONUSEDEF_CTOR_DECL
#include "engine/CActionUseDef.h"

CDefClassBase* FABLE_FASTCALL CActionUseDef::Alloc()
{
    return new CActionUseDef;
}