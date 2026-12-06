// CShopItemDef::Alloc() -- the def factory: new CShopItemDef (operator new 0x00BFEA1A, 0x48 bytes), then a tail jump to the out-of-line default constructor 0x004D405A when the block is not null
// Leaf: ?Alloc@CShopItemDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004D8411, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CShopItemDef@@SIPAVCDefClassBase@@XZ;
//   push 0x48 = sizeof(CShopItemDef) (header assert). Shape: `return new CShopItemDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CShopItemDef::CShopItemDef() 0x004D405A (??0CShopItemDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_CSHOPITEMDEF_ALLOC
#include "engine/CShopItemDef.h"

CDefClassBase* FABLE_FASTCALL CShopItemDef::Alloc()
{
    return new CShopItemDef;
}