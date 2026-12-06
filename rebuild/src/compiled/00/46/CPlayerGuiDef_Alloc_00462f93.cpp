// CPlayerGuiDef::Alloc() -- the def factory: new CPlayerGuiDef (operator new 0x00BFEA1A, 0xAB4 bytes), then a tail jump to the out-of-line default constructor 0x00459BB6 when the block is not null
// Leaf: ?Alloc@CPlayerGuiDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00462F93, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CPlayerGuiDef@@SIPAVCDefClassBase@@XZ;
//   push 0xAB4 = sizeof(CPlayerGuiDef) (header assert). Shape: `return new CPlayerGuiDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CPlayerGuiDef::CPlayerGuiDef() 0x00459BB6 (??0CPlayerGuiDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUIDEF_ALLOC
#define FABLE_RETAIL_CPLAYERGUIDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CPlayerGuiDef.h"

CDefClassBase* FABLE_FASTCALL CPlayerGuiDef::Alloc()
{
    return new CPlayerGuiDef;
}