// CHeroSuitDef::Alloc() -- the def factory: new CHeroSuitDef (operator new 0x00BFEA1A, 0x34 bytes), then a tail jump to the out-of-line default constructor 0x004E0900 when the block is not null
// Leaf: ?Alloc@CHeroSuitDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E2809, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CHeroSuitDef@@SIPAVCDefClassBase@@XZ;
//   push 0x34 = sizeof(CHeroSuitDef) (retail push; the header asserts no size). Shape: `return new CHeroSuitDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CHeroSuitDef::CHeroSuitDef() 0x004E0900 (??0CHeroSuitDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSUITDEF_COPY
#define FABLE_RETAIL_CHEROSUITDEF_ALLOC
#define FABLE_RETAIL_CHEROSUITDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CHeroSuitDef.h"

CDefClassBase* FABLE_FASTCALL CHeroSuitDef::Alloc()
{
    return new CHeroSuitDef;
}