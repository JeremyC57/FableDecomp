#ifndef FABLE_ENGINE_CSHOPITEM_H
#define FABLE_ENGINE_CSHOPITEM_H
#include "rebuild_abi.h"
// Original Ego_r TPI0x2d8e9, class V, and native0077603b copies seven words.
class CShopItem {
public:
#ifdef FABLE_RETAIL_CSHOPITEM_INLINE_CTOR
    // Add-only opt-in (B12B run 7, row 0x00775350 CTCShop::UpdateStock): the default constructor's body in the class, as the CTCShop TU
    // sees it. Retail expands it in map<long,CShopItem>::operator[] 0x00778280 (the seven stores 0x007782D1..0x00778301, the
    // UpdateStock TU's pick-any copy) and keeps it out of line at 0x004D4033 (same values: Quantity 0, PriceMultiplier 1, MaxStock 0,
    // RestockPeriod 1, the rest 0). Values and order as the landed operator[] owner STLmap_operator_00778280.cpp models them.
    CShopItem()
        : Quantity(0.0f), PriceMultiplier(1.0f), MaxStock(0.0f), RestockPeriod(1), RestockPeriodRandomness(0.0f),
          SalesPerDay(0.0f), SalesPerDayRandomness(0.0f) { }
#else
    CShopItem();
#endif
    float Quantity,PriceMultiplier,MaxStock;
    long RestockPeriod;
    float RestockPeriodRandomness,SalesPerDay,SalesPerDayRandomness;
};
FABLE_STATIC_ASSERT_AT(12, sizeof(CShopItem)==28);
#endif
