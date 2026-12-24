import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
M='+CTHING_HASTC_MATERIALISED'
Q=['+TRADE_COMPONENT_QUERY_PASS33','+CTHING_COMPONENT_QUERY_PASS27']
I0='    if (item.GetPBaseDef()->GetSubDef(&title_def)) {\n'
P='        item.PeekTC(&ptc_item);\n'
sweep('005bf654',[['+CDEFCLASSBASE_GETSUBDEF_CHEROTITLEDEF_SIZE_BODY'],['','+CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY'],['',M,Q,Q+[M]],['',(I0,'    bool is_title;\n    {\n        CDefPointer<const CThingBaseDef> base_def(item.GetPBaseDef());\n        is_title = base_def->GetSubDef(&title_def);\n    }\n    if (is_title) {\n')],['',(P,'        const CThing* thing = &item;\n        thing->PeekTC(&ptc_item);\n')]],top=8)
