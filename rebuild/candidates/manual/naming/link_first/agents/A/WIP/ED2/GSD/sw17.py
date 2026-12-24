import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
M='+CTHING_HASTC_MATERIALISED'
O='''        CCategory* category = std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(ptc_item->GetInventoryCategory()));
'''
F='std::find_if(%s, %s, CIsInventoryCategory(ptc_item->GetInventoryCategory()));\n'
V=['',(O,'        CIsInventoryCategory p(ptc_item->GetInventoryCategory());\n        std::vector<CCategory>::iterator last = Categories.end();\n        std::vector<CCategory>::iterator first = Categories.begin();\n        CCategory* category = std::find_if(first, last, p);\n'),
(O,'        CIsInventoryCategory p(ptc_item->GetInventoryCategory());\n        std::vector<CCategory>::iterator first = Categories.begin();\n        std::vector<CCategory>::iterator last = Categories.end();\n        CCategory* category = std::find_if(first, last, p);\n'),
(O,'        std::vector<CCategory>* categories = &Categories;\n        CCategory* category = '+F%('categories->begin()','categories->end()')),
(O,'        long id = ptc_item->GetInventoryCategory();\n        std::vector<CCategory>::iterator category = std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(id));\n'),
(O,'        CCategory* category = '+F%('(CCategory*)Categories.begin()','(CCategory*)Categories.end()')),
(O,'        CCategory* category = '+F%('&Categories[0]','Categories.end()'))]
B=['',('            return true;\n        }\n    }\n    return false;','            return true;\n        }\n        return false;\n    }\n    return false;'),('OnItemAdded(','this->OnItemAdded(')]
T=['',('        CTCHero* ptc_hero;\n        if (GetParentThing().GetTC(&ptc_hero))','        CThing* parent = ParentThing;\n        CTCHero* ptc_hero;\n        if (parent->GetTC(&ptc_hero))')]
sweep('005bf654',[['',M],V,B,T],top=6)
