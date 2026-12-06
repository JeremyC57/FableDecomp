// CRegionDef::Alloc() -- the def factory: new CRegionDef (operator new 0x00BFEA1A, 0xC4 bytes), then a tail jump to the out-of-line default constructor 0x004564B5 when the block is not null
// Leaf: ?Alloc@CRegionDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045D2B8, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CRegionDef@@SIPAVCDefClassBase@@XZ;
//   push 0xC4 = sizeof(CRegionDef) (header assert). Shape: `return new CRegionDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CRegionDef::CRegionDef() 0x004564B5 (??0CRegionDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGIONDEF_ALLOC
#define FABLE_RETAIL_CREGIONDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CRegionDef.h"

CDefClassBase* FABLE_FASTCALL CRegionDef::Alloc()
{
    return new CRegionDef;
}