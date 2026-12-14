// CTCShop::GetMaxStock uses the original const map lookup and rounds its stock cap.
// Leaf: ?GetMaxStock@CTCShop@@QBEJJ@Z
// Retail: 0x00772720, 101 bytes.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CTCSHOP_STOCKQUERIES
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_NOINLINE
#define FABLE_RETAIL_QUADRIC_INDEX_LOOKUP_PASS32
#include "engine/CTCShop.h"
#include "engine/GFFloatToLongCeil.h"

long CTCShop::GetMaxStock(long item) const
{
    std::map<long, CShopItem>::const_iterator stock = Stock.find(item);
    if (stock != Stock.end())
        return GFFloatToLongCeil(stock->second.MaxStock);
    return 0;
}
