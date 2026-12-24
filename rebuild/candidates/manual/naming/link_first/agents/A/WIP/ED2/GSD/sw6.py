import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
m=lambda x:('#define FABLE_RETAIL_%s\n'%x,'')
sweep('007744a0',[['','+CDEFCLASSBASE_GETSUBDEF_NOINLINE'],['',m('CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY'),m('CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY')],['',m('CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY')],['',('        shop_def->Test();\n','')]],top=10)
