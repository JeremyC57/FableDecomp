// CBossDef::Alloc() -- the def factory: new CBossDef (operator new 0x00BFEA1A, 0x54 bytes), then a tail jump to the out-of-line default constructor 0x004DE8C2 when the block is not null
// Leaf: ?Alloc@CBossDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E0D4C, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CBossDef@@SIPAVCDefClassBase@@XZ;
//   push 0x54 = sizeof(CBossDef) (retail push; the header asserts no size). Shape: `return new CBossDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CBossDef::CBossDef() 0x004DE8C2 (??0CBossDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBOSSDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CBossDef.h"

CDefClassBase* FABLE_FASTCALL CBossDef::Alloc()
{
    return new CBossDef;
}