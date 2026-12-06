// CFactionDef::Alloc() -- the def factory: new CFactionDef (operator new 0x00BFEA1A, 0x54 bytes), then a tail jump to the out-of-line default constructor 0x004564EB when the block is not null
// Leaf: ?Alloc@CFactionDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045D329, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CFactionDef@@SIPAVCDefClassBase@@XZ;
//   push 0x54 = sizeof(CFactionDef) (retail push; the header asserts no size). Shape: `return new CFactionDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CFactionDef::CFactionDef() 0x004564EB (??0CFactionDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CFACTIONDEF_ALLOC
#define FABLE_RETAIL_CFACTIONDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CFactionDef.h"

CDefClassBase* FABLE_FASTCALL CFactionDef::Alloc()
{
    return new CFactionDef;
}