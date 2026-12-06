// CHeroStatsDef::Alloc() -- the def factory: new CHeroStatsDef (operator new 0x00BFEA1A, 0x138 bytes), then a tail jump to the out-of-line default constructor 0x004560E1 when the block is not null
// Leaf: ?Alloc@CHeroStatsDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045CBE6, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CHeroStatsDef@@SIPAVCDefClassBase@@XZ;
//   push 0x138 = sizeof(CHeroStatsDef) (header assert). Shape: `return new CHeroStatsDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CHeroStatsDef::CHeroStatsDef() 0x004560E1 (??0CHeroStatsDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSTATSDEF_ALLOC
#define FABLE_RETAIL_CHEROSTATSDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CHeroStatsDef.h"

CDefClassBase* FABLE_FASTCALL CHeroStatsDef::Alloc()
{
    return new CHeroStatsDef;
}