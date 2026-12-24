import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
X=['','+CDEFPOINTER_RELEASE_POINTEE','+CDEFPOINTER_RELEASE_COUNTREF']+[['+CDEFPOINTER_RELEASE_SELFDELETING_POINTEE','+CIVCOUNTEDPOINTEEBASE_RELEASE_'+y] for y in ('ORIGINAL_SCOPES_PASS22','COUNT','DELETES')]
B='''    CDefPointer<const CShopDef> shop_def;
    if ('''
sweep('007744a0',[X,['','+CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26'],['',('        shop_def->Test();\n','        const CShopDef* def = shop_def.Get();\n        def->Test();\n')]],top=12)
