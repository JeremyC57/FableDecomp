// CTCShop::GetStockList copies each stock quantity to the returned item map, rounding upward.
// Flags: /O2 /Oy /W3
// Leaf: ?GetStockList@CTCShop@@QBE?BV?$map@JJU?$less@J@std@@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@XZ
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CTCSHOP_GETSTOCKLIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_LONG_LONG_STOCK_MAP_PASS33
#include "engine/CTCShop.h"
#include "engine/GFFloatToLongCeil.h"

const std::map<long, long> CTCShop::GetStockList() const
{
    std::map<long, long> stock;
    for (std::map<long, CShopItem>::const_iterator it = Stock.begin(); it != Stock.end(); ++it)
        stock[(*it).first] = GFFloatToLongCeil((*it).second.Quantity);
    return stock;
}
