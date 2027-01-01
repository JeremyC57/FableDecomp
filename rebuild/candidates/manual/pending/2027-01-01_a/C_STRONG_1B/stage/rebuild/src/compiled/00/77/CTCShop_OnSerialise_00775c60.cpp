// CTCShop::OnSerialise(CPersistContext&, bool) -- save or restore current stock and shop counters
// Leaf: ?OnSerialise@CTCShop@@UAEXAAVCPersistContext@@_N@Z
// The map, tree and vector bodies come from the shared STLport headers; CShopItem() is expanded in map::operator[] 0x00778280 as in Fable.exe.
#define FABLE_RETAIL_CSHOPITEM_INLINE_CTOR
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE   // vector<CCharString>::_M_insert_overflow 0x00433530 has it expanded
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#include "fable_string.h"
#ifdef _MSC_VER
#pragma optimize("s", on)      // the kept copy of the inline CShopItem() 0x004D4033 is a size body
#endif
#include "engine/CShopItem.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/CTCShop.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefString.h"
#include "engine/CPersistContext.h"
void CTCShop::OnSerialise(CPersistContext& context,bool in_game)
{
    CTCBase::OnSerialise(context,in_game);
    if(context.IsSaving()) {
        if(in_game) {
            std::vector<CCharString> current_stock_item_defs_keys;
            std::vector<float> current_stock_item_defs_quantity;
            std::vector<float> current_stock_item_defs_max_stock;
            std::map<long,CShopItem>::iterator end_it=Stock.end();
            std::map<long,CShopItem>::iterator it=Stock.begin();
            for(;it!=end_it;++it) {
                current_stock_item_defs_keys.push_back(GetDefinitionManager().GetDefNameFromGlobalIndex(it->first));
                current_stock_item_defs_quantity.push_back(it->second.Quantity);
                current_stock_item_defs_max_stock.push_back(it->second.MaxStock);
            }
            context.TransferVector("StockItemDefsKeys",current_stock_item_defs_keys);
            context.TransferVector("StockItemDefsQuantity",current_stock_item_defs_quantity);
            context.TransferVector("StockItemDefsMaxStock",current_stock_item_defs_max_stock);
            context.Transfer("DayLastChecked",DayLastChecked,0L);
            context.Transfer("GoldDonated",GoldDonated,0L);
            context.Transfer("SpecialItem",SpecialItem,-1L);
            context.Transfer("DaysSinceSpecialItemPlaced",DaysSinceSpecialItemPlaced,0L);
        }
    } else {
        std::vector<CCharString> current_stock_item_defs_keys;
        std::vector<float> current_stock_item_defs_quantity;
        std::vector<float> current_stock_item_defs_max_stock;
        context.TransferVector("StockItemDefsKeys",current_stock_item_defs_keys);
        context.TransferVector("StockItemDefsQuantity",current_stock_item_defs_quantity);
        context.TransferVector("StockItemDefsMaxStock",current_stock_item_defs_max_stock);
        context.Transfer("DayLastChecked",DayLastChecked,0L);
        context.Transfer("GoldDonated",GoldDonated,0L);
        context.Transfer("SpecialItem",SpecialItem,-1L);
        context.Transfer("DaysSinceSpecialItemPlaced",DaysSinceSpecialItemPlaced,0L);
        if(current_stock_item_defs_keys.size()>0) {
            Stock.clear();
            for(long n=0;n<current_stock_item_defs_keys.size();++n) {
                long def_index=GetDefinitionManager().GetDefGlobalIndexFromName(current_stock_item_defs_keys[n]);
                if(def_index>0 && FindDefaultStockItem(def_index)) {
                    CShopItem item=*FindDefaultStockItem(def_index);
                    item.Quantity=current_stock_item_defs_quantity[n];
                    item.MaxStock=current_stock_item_defs_max_stock[n];
                    Stock[def_index]=item;
                }
            }
        }
    }
}