// CArmourDef::Alloc() -- the def factory: new CArmourDef (operator new 0x00BFEA1A, 0x6C bytes), then a tail jump to the out-of-line default constructor 0x00458573 when the block is not null
// Leaf: ?Alloc@CArmourDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004615E5, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CArmourDef@@SIPAVCDefClassBase@@XZ;
//   push 0x6C = sizeof(CArmourDef) (header assert). Shape: `return new CArmourDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CArmourDef::CArmourDef() 0x00458573 (??0CArmourDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARMOURDEF_ALLOC
#define FABLE_RETAIL_CARMOURDEF_COPY_DECLS
#define FABLE_RETAIL_CARMOURDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CArmourDef.h"

CDefClassBase* FABLE_FASTCALL CArmourDef::Alloc()
{
    return new CArmourDef;
}