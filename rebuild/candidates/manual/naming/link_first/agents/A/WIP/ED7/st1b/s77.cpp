// CTCShop::OnSerialise(CPersistContext&, bool) -- save or restore current stock and shop counters
// Leaf: ?OnSerialise@CTCShop@@UAEXAAVCPersistContext@@_N@Z
// Genuine STLport algorithms restored below; local adaptation uses existing declarations.
/*
 *
 *
 * Copyright (c) 1994
 * Hewlett-Packard Company
 *
 * Copyright (c) 1996,1997
 * Silicon Graphics Computer Systems, Inc.
 *
 * Copyright (c) 1997
 * Moscow Center for SPARC Technology
 *
 * Copyright (c) 1999 
 * Boris Fomitchev
 *
 * This material is provided "as is", with absolutely no warranty expressed
 * or implied. Any use is at your own risk.
 *
 * Permission to use or copy this software for any purpose is hereby granted 
 * without fee, provided the above notices are retained on all copies.
 * Permission to modify the code and to distribute modified code is granted,
 * provided the above notices are retained, and a notice that the code was
 * modified is included with the above copyright notice.
 *
 * Modified CRP 7/10/00 for improved conformance / efficiency on insert_unique /
 * insert_equal with valid hint -- efficiency is improved all around, and it is
 * should now be standard conforming for complexity on insert point immediately
 * after hint (amortized constant time).
 *
 */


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