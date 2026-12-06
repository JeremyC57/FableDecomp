// CInventoryDef::Alloc() -- the def factory: new CInventoryDef (operator new 0x00BFEA1A, 0xA34 bytes), then a tail jump to the out-of-line default constructor 0x004550AC when the block is not null
// Leaf: ?Alloc@CInventoryDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045BD24, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CInventoryDef@@SIPAVCDefClassBase@@XZ;
//   push 0xA34 = sizeof(CInventoryDef) (header assert). Shape: `return new CInventoryDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CInventoryDef::CInventoryDef() 0x004550AC (??0CInventoryDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINVENTORYDEF_TRANSFER
#define FABLE_RETAIL_CINVENTORYDEF_ALLOC
#define FABLE_RETAIL_CINVENTORYDEF_RTTI_DECLS
#define FABLE_RETAIL_CINVENTORYDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CInventoryDef.h"

CDefClassBase* FABLE_FASTCALL CInventoryDef::Alloc()
{
    return new CInventoryDef;
}