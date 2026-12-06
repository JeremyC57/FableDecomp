// CBrainDef::Alloc() -- the def factory: new CBrainDef (operator new 0x00BFEA1A, 0x60 bytes), then a tail jump to the out-of-line default constructor 0x00459A6F when the block is not null
// Leaf: ?Alloc@CBrainDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00462E12, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CBrainDef@@SIPAVCDefClassBase@@XZ;
//   push 0x60 = sizeof(CBrainDef) (retail push; the header asserts no size). Shape: `return new CBrainDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CBrainDef::CBrainDef() 0x00459A6F (??0CBrainDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_CBRAINDEF_ALLOC
#define FABLE_RETAIL_CBRAINDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CBrainDef.h"

CDefClassBase* FABLE_FASTCALL CBrainDef::Alloc()
{
    return new CBrainDef;
}