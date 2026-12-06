// CBedDef::Alloc() -- the def factory: new CBedDef (operator new 0x00BFEA1A, 0x3C bytes), then a tail jump to the out-of-line default constructor 0x004D7A25 when the block is not null
// Leaf: ?Alloc@CBedDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004DA7F3, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CBedDef@@SIPAVCDefClassBase@@XZ;
//   push 0x3C = sizeof(CBedDef) (header assert). Shape: `return new CBedDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CBedDef::CBedDef() 0x004D7A25 (??0CBedDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBEDDEF_RTTI_DECLS
#define FABLE_RETAIL_CBEDDEF_ALLOC
#define FABLE_RETAIL_CBEDDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CBedDef.h"

CDefClassBase* FABLE_FASTCALL CBedDef::Alloc()
{
    return new CBedDef;
}