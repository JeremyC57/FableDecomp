// CCarrySlotDef::Alloc() -- the def factory: new CCarrySlotDef (operator new 0x00BFEA1A, 0x38 bytes), then a tail jump to the out-of-line default constructor 0x0044C1DC when the block is not null
// Leaf: ?Alloc@CCarrySlotDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044F73D, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCarrySlotDef@@SIPAVCDefClassBase@@XZ;
//   push 0x38 = sizeof(CCarrySlotDef) (header assert). Shape: `return new CCarrySlotDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCarrySlotDef::CCarrySlotDef() 0x0044C1DC (??0CCarrySlotDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARRYSLOTDEF_ALLOC
#define FABLE_RETAIL_CCARRYSLOTDEF_RTTI_DECLS
#define FABLE_RETAIL_CCARRYSLOTDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CCarrySlotDef.h"

CDefClassBase* FABLE_FASTCALL CCarrySlotDef::Alloc()
{
    return new CCarrySlotDef;
}