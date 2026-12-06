// CBuyableHouseDef::Alloc() -- the def factory: new CBuyableHouseDef (operator new 0x00BFEA1A, 0x4C bytes), then a tail jump to the out-of-line default constructor 0x004DDB2C when the block is not null
// Leaf: ?Alloc@CBuyableHouseDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E0148, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CBuyableHouseDef@@SIPAVCDefClassBase@@XZ;
//   push 0x4C = sizeof(CBuyableHouseDef) (header assert). Shape: `return new CBuyableHouseDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CBuyableHouseDef::CBuyableHouseDef() 0x004DDB2C (??0CBuyableHouseDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBUYABLEHOUSEDEF_RTTI_DECLS
#define FABLE_RETAIL_CBUYABLEHOUSEDEF_ALLOC
#define FABLE_RETAIL_CBUYABLEHOUSEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CBuyableHouseDef.h"

CDefClassBase* FABLE_FASTCALL CBuyableHouseDef::Alloc()
{
    return new CBuyableHouseDef;
}