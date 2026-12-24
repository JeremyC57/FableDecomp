import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
I0='    if (item.GetPBaseDef()->GetSubDef(&title_def)) {\n'
X=['',(I0,'    bool is_title;\n    {\n        CDefPointer<const CThingBaseDef> base_def = item.GetPBaseDef();\n        is_title = base_def->GetSubDef(&title_def);\n    }\n    if (is_title) {\n'),(I0,'    bool is_title = item.GetPBaseDef()->GetSubDef(&title_def);\n    if (is_title) {\n'),(I0,'    const CThing& const_item = item;\n'+I0.replace('item.','const_item.'))]
P='        item.PeekTC(&ptc_item);\n'
Y=['',(P,'        const CThing* pitem = &item;\n        pitem->PeekTC(&ptc_item);\n'),(P,'        const CThing& const_item = item;\n        const_item.PeekTC(&ptc_item);\n')]
G='GetParentThing().GetTC'
Z=['',(G,'ParentThing->GetTC')]
V=['',('SetTitle(item.GetDefGlobalIndex())','SetTitle((long)(unsigned short)item.GetDefGlobalIndex())'),('''        CTCHero* ptc_hero;
        if (GetParentThing().GetTC(&ptc_hero))
''','''        CThing& parent = GetParentThing();
        CTCHero* ptc_hero;
        if (parent.GetTC(&ptc_hero))
''')]
sweep('005bf654',[X,Y,Z],top=8)
