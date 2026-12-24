import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
A='''            CShopItem& item = Stock[it->Type];
            item = it->Item;
            item.Quantity = std::max(item.Quantity, item.MaxStock);
'''
V=['',(A,A.replace('CShopItem& item = Stock[it->Type];\n            item = it->Item;','CShopItem& item = Stock[it->Type] = it->Item;')),(A,A.replace('item = it->Item;','const CShopItem& source = it->Item;\n            item = source;')),(A,A.replace('CShopItem& item = Stock[it->Type];','const CShopItemDef& item_def = *it;\n            CShopItem& item = Stock[item_def.Type];').replace('it->Item','item_def.Item')),
(A,'''            const CShopItemDef& item_def = *it;
            Stock[item_def.Type] = item_def.Item;
            CShopItem& item = Stock[item_def.Type];
            item.Quantity = std::max(item.Quantity, item.MaxStock);
'''),(A,A.replace('std::max(item.Quantity, item.MaxStock)','item.Quantity < item.MaxStock ? item.MaxStock : item.Quantity')),(A,A.replace('std::max(item.Quantity, item.MaxStock)','std::max(item.MaxStock, item.Quantity)'))]
W_=['',('for (std::vector<CShopItemDef>::const_iterator it','for (const CShopItemDef* it')]
sweep('007744a0',[V,W_],top=8)
