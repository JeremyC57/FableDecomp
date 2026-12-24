import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
G='    DayLastChecked = GetWorld().PeekGameTimeManager().GetDayCount() - 30;\n'
D1='    CDefPointer<const CShopDef> shop_def;\n'
T='    CDefPointer<const CThingBaseDef> thing_def;\n'
Z=['',(G,'    long day = GetWorld().PeekGameTimeManager().GetDayCount();\n    DayLastChecked = day - 30;\n'),(G,'    const CGameTimeManager& time_manager = GetWorld().PeekGameTimeManager();\n    DayLastChecked = time_manager.GetDayCount() - 30;\n'),(G,'    DayLastChecked = GetWorld().GetGameTimeManager().GetDayCount() - 30;\n'),(G,G.replace('- 30','+ -30'))]
Y=['',[(D1,''),(T,T+D1)],[(D1,''),(T,D1+T)]]
X=['',[('for (std::vector<CShopItemDef>::const_iterator it = shop_def->DefaultStock.begin(); it != shop_def->DefaultStock.end(); ++it) {','std::vector<CShopItemDef>::const_iterator it = shop_def->DefaultStock.begin();\n while (it != shop_def->DefaultStock.end()) {'),('item.MaxStock);\n','item.MaxStock);\n ++it;\n')],[('for (std::vector<CShopItemDef>::const_iterator it = shop_def->DefaultStock.begin(); it != shop_def->DefaultStock.end(); ++it) {','std::vector<CShopItemDef>::const_iterator it;\n for (it = shop_def->DefaultStock.begin(); it != shop_def->DefaultStock.end(); it++) {')],[('for (std::vector<CShopItemDef>::const_iterator it = shop_def->DefaultStock.begin(); it','std::vector<CShopItemDef>::const_iterator it = shop_def->DefaultStock.begin();\n for (; it')]]
sweep('007744a0',[X,Y,Z],top=6)
