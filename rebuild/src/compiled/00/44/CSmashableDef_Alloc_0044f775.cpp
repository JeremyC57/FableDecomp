// CSmashableDef::Alloc() -- the def factory: new CSmashableDef (operator new 0x00BFEA1A, 0x30 bytes), then a tail jump to the out-of-line default constructor 0x0044C213 when the block is not null
// Leaf: ?Alloc@CSmashableDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044F775, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSmashableDef@@SIPAVCDefClassBase@@XZ;
//   push 0x30 = sizeof(CSmashableDef) (header assert). Shape: `return new CSmashableDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSmashableDef::CSmashableDef() 0x0044C213 (??0CSmashableDef@@QAE@XZ, FableWin.pdb name set only: one PDB; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSMASHABLEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CSMASHABLEDEF_ALLOC
#define FABLE_RETAIL_CSMASHABLEDEF_CTOR_DECL
#include "engine/CSmashableDef.h"

CDefClassBase* FABLE_FASTCALL CSmashableDef::Alloc()
{
    return new CSmashableDef;
}