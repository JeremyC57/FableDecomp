import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
Q=['+TRADE_COMPONENT_QUERY_PASS33','+CTHING_COMPONENT_QUERY_PASS27']
C0='''        CCategory* category = std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(ptc_item->GetInventoryCategory()));
        if (category->AddItem('''
I0='    if (item.GetPBaseDef()->GetSubDef(&title_def)) {\n'
P='        item.PeekTC(&ptc_item);\n'
sweep('005bf654',[[Q,Q+['+CTHING_HASTC_MATERIALISED'],Q[:1]],['',(C0,'''        CIsInventoryCategory predicate(ptc_item->GetInventoryCategory());
        CCategory* category = std::find_if(Categories.begin(), Categories.end(), predicate);
        if (category->AddItem('''),(C0,'''        std::vector<CCategory>& categories = Categories;
        CCategory* category = std::find_if(categories.begin(), categories.end(), CIsInventoryCategory(ptc_item->GetInventoryCategory()));
        if (category->AddItem(''')],['',(P,'        ((const CThing&)item).PeekTC(&ptc_item);\n')],
['',(I0,'    bool is_title;\n    {\n        CDefPointer<const CThingBaseDef> base_def = item.GetPBaseDef();\n        is_title = base_def->GetSubDef(&title_def);\n    }\n    if (is_title) {\n')]],top=8)
