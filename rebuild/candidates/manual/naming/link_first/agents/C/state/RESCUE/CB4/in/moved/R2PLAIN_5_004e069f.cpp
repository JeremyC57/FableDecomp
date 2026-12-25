// CShopItemDef::Copy(const CDefClassBase* source) -- the virtual def copy: the definition base's assignment (out of line), then Type and the seven-dword CShopItem block from the source cast to this class
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E069F, length 36 bytes.
// Leaf: ?Copy@CShopItemDef@@UAEXPBVCDefClassBase@@@Z
// Callees: the definition base's operator= @ 0x00431F10 (the landed CCardDef::Copy 0x0067C980 calls the same base).
// Layout: engine/CShopItemDef.h (Type +0x28, the CShopItem fields flattened at +0x2c..+0x44). Retail copies the
// CShopItem as ONE 28-byte block (`push 7 ; pop ecx ; rep movsd`), so the seven flattened fields are viewed through a
// local CShopItem record (the member type the header names in its comments).
// Shape: the source loaded into esi before the base call and kept, `this` in edi; `push 7 ; pop ecx` = /Os.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#include "engine/CShopItemDef.h"

void CShopItemDef::Copy(const CDefClassBase* source)
{
    const CShopItemDef* other = static_cast<const CShopItemDef*>(source);
    CDefClassBase::operator=(*other);
    Type = other->Type;
    Item = other->Item;
}
