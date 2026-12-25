// CShopItemDef::Copy(const CDefClassBase*) -- assign from a definition of the same class: the base part out of line, then Type and the shop item
// Leaf: ?Copy@CShopItemDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E069F, 36 bytes, thiscall, `ret 4`; slot 19 of its class table. Name: Ego_r.pdb 0x004FA000, FableWin.pdb 0x01BA72A4.
// Callee: CDefClassBase::operator= 0x00431F10.
// Shape: the compiler's own assignment, expanded; the CShopItem goes as one block of 28 bytes (`push 7 ; pop ecx ; rep movsd`), /Os.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_CSHOPITEMDEF_ASSIGN_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CShopItemDef.h"
void CShopItemDef::Copy(const CDefClassBase* source)
{
    *this = *static_cast<const CShopItemDef*>(source);
}
