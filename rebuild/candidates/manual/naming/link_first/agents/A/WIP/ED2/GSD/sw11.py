import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
M='+CTHING_HASTC_MATERIALISED'
P='        item.PeekTC(&ptc_item);\n'
I0='    if (item.GetPBaseDef()->GetSubDef(&title_def)) {\n'
C0='''        CCategory* category = std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(ptc_item->GetInventoryCategory()));
        if (category->AddItem('''
sweep('005bf654',[[M,[M,'+TRADE_COMPONENT_QUERY_PASS33'],[M,'+CTHING_COMPONENT_QUERY_PASS27']],['',('GetParentThing().GetTC','ParentThing->GetTC')],['',(P,'        const CThing& const_item = item;\n        const_item.PeekTC(&ptc_item);\n')],
['',(I0,'    bool is_title;\n    {\n        CDefPointer<const CThingBaseDef> base_def = item.GetPBaseDef();\n        is_title = base_def->GetSubDef(&title_def);\n    }\n    if (is_title) {\n')],['',(C0,'''        std::vector<CCategory>& categories = Categories;
        CCategory* category = std::find_if(categories.begin(), categories.end(), CIsInventoryCategory(ptc_item->GetInventoryCategory()));
        if (category->AddItem(''')]],top=8)
