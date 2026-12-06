// CTrophyDef::Alloc() -- the def factory: new CTrophyDef (operator new 0x00BFEA1A, 0x64 bytes), then a tail jump to the out-of-line default constructor 0x004D36FE when the block is not null
// Leaf: ?Alloc@CTrophyDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004D7F7B, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CTrophyDef@@SIPAVCDefClassBase@@XZ;
//   push 0x64 = sizeof(CTrophyDef) (header assert). Shape: `return new CTrophyDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CTrophyDef::CTrophyDef() 0x004D36FE (??0CTrophyDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTROPHYDEF
#define FABLE_RETAIL_CTROPHYDEF_RTTI_DECLS
#define FABLE_RETAIL_CTROPHYDEF_ALLOC
#define FABLE_RETAIL_CTROPHYDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CTrophyDef.h"

CDefClassBase* FABLE_FASTCALL CTrophyDef::Alloc()
{
    return new CTrophyDef;
}