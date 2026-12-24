import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
A='''            CShopItem& item = Stock[it->Type];
            item = it->Item;
            item.Quantity = std::max(item.Quantity, item.MaxStock);
'''
V=['',(A,'''            Stock[it->Type] = it->Item;
            CShopItem& item = Stock[it->Type];
            item.Quantity = std::max(item.Quantity, item.MaxStock);
'''),(A,A.replace('std::max(item.Quantity, item.MaxStock)','item.Quantity < item.MaxStock ? item.MaxStock : item.Quantity')),(A,A.replace('std::max(item.Quantity, item.MaxStock)','std::max(item.MaxStock, item.Quantity)')),
(A,A.replace('CShopItem& item','CShopItem* item').replace('= Stock','= &Stock').replace(' item = it','*item = it').replace('item.','item->')),
(A,A.replace('CShopItem& item = Stock[it->Type];','const CShopItem& source = it->Item;\n CShopItem& item = Stock[it->Type];').replace('item = it->Item','item = source')),
(A,A.replace('CShopItem& item = Stock[it->Type];','CShopItem& item = Stock[(*it).Type];').replace('it->Item','(*it).Item'))]
W_=['',('::const_iterator it = ','::iterator it = const_cast<std::vector<CShopItemDef>&>'),('for (std::vector<CShopItemDef>::const_iterator it = shop_def->DefaultStock.begin(); it != shop_def->DefaultStock.end(); ++it) {','const std::vector<CShopItemDef>& stock = shop_def->DefaultStock;\nfor (std::vector<CShopItemDef>::const_iterator it = stock.begin(); it != stock.end(); ++it) {'),
('#include "engine/CShopDef.h"','template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }\n#include "engine/CShopDef.h"')]
sweep('007744a0',[V,W_],top=8)
