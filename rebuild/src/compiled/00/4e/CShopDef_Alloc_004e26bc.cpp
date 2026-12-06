// CShopDef::Alloc() -- the def factory: new CShopDef (operator new 0x00BFEA1A, 0xD0 bytes), then a tail jump to the out-of-line default constructor 0x004E06C3 when the block is not null
// Leaf: ?Alloc@CShopDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E26BC, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CShopDef@@SIPAVCDefClassBase@@XZ;
//   push 0xD0 = sizeof(CShopDef) (header assert). Shape: `return new CShopDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CShopDef::CShopDef() 0x004E06C3 (??0CShopDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CShopDef.h"

CDefClassBase* FABLE_FASTCALL CShopDef::Alloc()
{
    return new CShopDef;
}