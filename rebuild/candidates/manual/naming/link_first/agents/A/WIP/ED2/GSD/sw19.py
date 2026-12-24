import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
Q=['+TRADE_COMPONENT_QUERY_PASS33','+CTHING_COMPONENT_QUERY_PASS27']
P='        const CTCInventoryItem* ptc_item = 0;\n        item.PeekTC(&ptc_item);\n'
A='''            OnItemAdded(item.GetDefGlobalIndex(), add_quick_access, silent);
            return true;
        }
'''
G='''        CTCHero* ptc_hero;
        if (GetParentThing().GetTC(&ptc_hero))
            ptc_hero->SetTitle(item.GetDefGlobalIndex());
'''
sweep('005bf654',[['',Q[0],Q[1]],['',(P,'        const CTCInventoryItem* ptc_item = 0;\n        const CThing& thing = item;\n        thing.PeekTC(&ptc_item);\n'),('category->AddItem(item,','category->AddItem((CThing&)item,')],
['',(A,'            const long def_index = item.GetDefGlobalIndex();\n            OnItemAdded(def_index, add_quick_access, silent);\n            return true;\n        }\n'),(A,'            const CThingBaseDef* d = 0;\n'+A)],
['',(G,G.replace('            ptc_hero->SetTitle(item.GetDefGlobalIndex());\n','{\n            long def_index = item.GetDefGlobalIndex();\n            ptc_hero->SetTitle(def_index);\n }\n')),(G,G.replace('CTCHero* ptc_hero;','CTCHero* ptc_hero = 0;')),(G,'        CThing& parent = GetParentThing();\n'+G.replace('GetParentThing()','parent'))]],top=5)
