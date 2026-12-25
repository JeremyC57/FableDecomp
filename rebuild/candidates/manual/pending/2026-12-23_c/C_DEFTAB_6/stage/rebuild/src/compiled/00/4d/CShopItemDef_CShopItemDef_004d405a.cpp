// CShopItemDef::CShopItemDef() -- the base constructor out of line, the class table, the CShopItem member at +0x2c out of line, Type cleared
// Leaf: ??0CShopItemDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D405A, 30 bytes, thiscall, plain `ret`; class table 0x0123B644 (RTTI .?AVCShopItemDef@@ : CSubDefClassBase).
// Callees: CSubDefClassBase::CSubDefClassBase 0x0044C0C0, CShopItem::CShopItem 0x004D4033.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#include "fable_compiler.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CShopItemDef.h"
CShopItemDef::CShopItemDef()
{
    Type = 0;
}
