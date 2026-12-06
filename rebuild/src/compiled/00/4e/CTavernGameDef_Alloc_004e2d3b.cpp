// CTavernGameDef::Alloc() -- the def factory: new CTavernGameDef (operator new 0x00BFEA1A, 0x1A4 bytes), then a tail jump to the out-of-line default constructor 0x004E1049 when the block is not null
// Leaf: ?Alloc@CTavernGameDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E2D3B, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CTavernGameDef@@SIPAVCDefClassBase@@XZ;
//   push 0x1A4 = sizeof(CTavernGameDef) (header assert). Shape: `return new CTavernGameDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CTavernGameDef::CTavernGameDef() 0x004E1049 (??0CTavernGameDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CTavernGameDef.h"

CDefClassBase* FABLE_FASTCALL CTavernGameDef::Alloc()
{
    return new CTavernGameDef;
}