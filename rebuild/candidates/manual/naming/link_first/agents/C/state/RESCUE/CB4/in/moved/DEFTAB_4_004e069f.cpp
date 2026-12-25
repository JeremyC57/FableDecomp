// CShopItemDef::Copy(const CDefClassBase* other) -- copy every member of another CShopItemDef
// Leaf: ?Copy@CShopItemDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E069F.
// Name: slot 19 of the class table 0x0123B644; Ego_r.pdb 0x004FA000, FableWin.pdb 0x01BA72A4.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_CSHOPITEMDEF_ALLOC
#include "engine/CShopItemDef.h"
#pragma optimize("s", on)

void CShopItemDef::Copy(const CDefClassBase* other)
{
    *this = *(const CShopItemDef*)other;
}
