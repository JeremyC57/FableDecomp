// behaviour test for 0x004E069F: CShopItemDef::Copy assigns the base part once, then Type and the seven members of the shop item, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
#include <cstdio>

static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned int words[10];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 10; ++i) words[i] = other.words[i]; return *this; }
};
class CShopItem { public: float Quantity, PriceMultiplier, MaxStock; int RestockPeriod; float RestockPeriodRandomness, SalesPerDay, SalesPerDayRandomness; };
class CShopItemDef : public CDefClassBase { public:
    int Type;
    CShopItem Item;
    void Copy(const CDefClassBase* source);
};
void CShopItemDef::Copy(const CDefClassBase* source)
{
    *this = *static_cast<const CShopItemDef*>(source);
}
static bool Same(const CShopItemDef& a, const CShopItemDef& b)
{
    for (int i = 0; i < 10; ++i) if (a.words[i] != b.words[i]) return false;
    return a.Type == b.Type && a.Item.Quantity == b.Item.Quantity && a.Item.PriceMultiplier == b.Item.PriceMultiplier && a.Item.MaxStock == b.Item.MaxStock
        && a.Item.RestockPeriod == b.Item.RestockPeriod && a.Item.RestockPeriodRandomness == b.Item.RestockPeriodRandomness
        && a.Item.SalesPerDay == b.Item.SalesPerDay && a.Item.SalesPerDayRandomness == b.Item.SalesPerDayRandomness;
}

int main()
{
    CShopItemDef a, b;
    for (int i = 0; i < 10; ++i) { a.words[i] = i + 1; b.words[i] = 0; }
    a.Type = 7; a.Item.Quantity = 1.5f; a.Item.PriceMultiplier = 2.0f; a.Item.MaxStock = 30.0f; a.Item.RestockPeriod = 12;
    a.Item.RestockPeriodRandomness = 0.25f; a.Item.SalesPerDay = 4.0f; a.Item.SalesPerDayRandomness = 0.5f;
    b.Type = 0;
    b.Copy(&a);
    if (g_baseCopies != 1 || !Same(a, b) || a.words[0] != 1 || a.Type != 7) {
        std::printf("004e069f_TEST FAIL\n");
        return 1;
    }
    std::printf("004e069f_TEST PASS\n");
    return 0;
}
