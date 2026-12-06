// CAIScratchpadDef::Alloc() -- the def factory: new CAIScratchpadDef (operator new 0x00BFEA1A, 0x9C bytes), then a tail jump to the out-of-line default constructor 0x007ABB30 when the block is not null
// Leaf: ?Alloc@CAIScratchpadDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004D4E07, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIScratchpadDef@@SIPAVCDefClassBase@@XZ;
//   push 0x9C = sizeof(CAIScratchpadDef) (header assert). Shape: `return new CAIScratchpadDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CAIScratchpadDef::CAIScratchpadDef() 0x007ABB30 (??0CAIScratchpadDef@@AAE@XZ, Ego_r.pdb + FableWin.pdb, private; landed row, respelt in this unit). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
// Unit: lands with the re-authored ctor row 0x007ABB30 (payload_relanded.json), which now defines the private ??0CAIScratchpadDef@@AAE@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAISCRATCHPADDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISCRATCHPADDEF_ALLOC
#define FABLE_RETAIL_CAISCRATCHPADDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CAIScratchpadDef.h"

CDefClassBase* FABLE_FASTCALL CAIScratchpadDef::Alloc()
{
    return new CAIScratchpadDef;
}