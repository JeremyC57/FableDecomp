import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
i=lambda h:'#include "%s"\n'%h
F=i('stlport/fable_containers.h')
mv=lambda h:[(i(h),''),(F,i(h)+F)]
A='''            CShopItem& item = Stock[it->Type];
            item = it->Item;
'''
sweep('007744a0',[['',mv('engine/CDefPointer.h'),mv('engine/CTCShop.h'),mv('engine/CShopDef.h'),mv('engine/CWorld.h'),mv('engine/CThingBaseDef.h'),mv('engine/CGameDefinitionManager.h'),mv('engine/CThing.h'),[(i('engine/CIntelligentPointer.h'),'')],[(i('stlport/fable_algorithm.h'),'')],'+CDEFCLASSBASE_GETSUBDEF_NOINLINE',['+CDEFCLASSBASE_GETSUBDEF_NOINLINE',mv('engine/CDefPointer.h')[0],mv('engine/CDefPointer.h')[1]],'+CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26','+CRESOURCELIST_X','+CDEFPOINTER_EQUAL','+CDEFPOINTER_RESET']],top=5)
