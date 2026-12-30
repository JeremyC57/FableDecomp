// CShopItem::CShopItem() -- an empty stock entry: price multiplier 1, restock period 1, everything else 0
// Leaf: ??0CShopItem@@QAE@XZ
// Name: FableWin.pdb and Ego_d.pdb. Retail: Fable.exe (TLC, VC7.1) @ 0x004D4033, 39 bytes.
// Written in the class (FableWin.pdb: tc_shop.hpp, line 15), so the unit writes it as a pick-any copy. 0x00778280 expands it.
#define FABLE_RETAIL_CSHOPITEM_INLINE_CTOR
#pragma optimize("s", on)
#include "engine/CShopItem.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

namespace {
// Fidelity: scaffolding, not retail (never called): an array takes the address of the constructor, so the unit writes it.
CShopItem* MakeThree()
{
    return new CShopItem[3];
}
}
