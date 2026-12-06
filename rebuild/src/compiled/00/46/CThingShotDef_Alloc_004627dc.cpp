// CThingShotDef::Alloc() -- the def factory: new CThingShotDef (operator new 0x00BFEA1A, 0xAC bytes), then a tail jump to the out-of-line default constructor 0x00458D3F when the block is not null
// Leaf: ?Alloc@CThingShotDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004627DC, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingShotDef@@SIPAVCDefClassBase@@XZ;
//   push 0xAC = sizeof(CThingShotDef) (header assert). Shape: `return new CThingShotDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CThingShotDef::CThingShotDef() 0x00458D3F (??0CThingShotDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGSHOTDEF_ALLOC
#define FABLE_RETAIL_CTHINGSHOTDEF_RTTI_DECLS
#define FABLE_RETAIL_CTHINGSHOTDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CThingShotDef.h"

CDefClassBase* FABLE_FASTCALL CThingShotDef::Alloc()
{
    return new CThingShotDef;
}