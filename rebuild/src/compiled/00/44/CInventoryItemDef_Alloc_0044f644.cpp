// CInventoryItemDef::Alloc() -- the def factory: new CInventoryItemDef (operator new 0x00BFEA1A, 0x70 bytes), then a tail jump to the out-of-line default constructor 0x0044C108 when the block is not null
// Leaf: ?Alloc@CInventoryItemDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044F644, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CInventoryItemDef@@SIPAVCDefClassBase@@XZ;
//   push 0x70 = sizeof(CInventoryItemDef) (header assert). Shape: `return new CInventoryItemDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CInventoryItemDef::CInventoryItemDef() 0x0044C108 (??0CInventoryItemDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
// Pilot row (coordinator, 2026-12-06), authored from pending/2026-12-06_alloc_factories/pilot/ with the R1 marker added to its opt-in.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CINVENTORYITEMDEF_ALLOC
#define FABLE_RETAIL_CINVENTORYITEMDEF_COPY_DECLS
#define FABLE_RETAIL_CINVENTORYITEMDEF_DEF_OVERRIDES
#include "engine/CInventoryItemDef.h"

CDefClassBase* FABLE_FASTCALL CInventoryItemDef::Alloc()
{
    return new CInventoryItemDef;
}