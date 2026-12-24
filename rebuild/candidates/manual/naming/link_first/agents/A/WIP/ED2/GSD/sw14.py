import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
I='#include "engine/CDefClassBase_GetSubDef.h"\n'
mv=lambda b:[(I,''),(b,I+b)]
sweep('005af64e',[['',('#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE\n','')],['',mv('#include "engine/ETCInterfaceType.h"\n'),mv('#pragma auto_inline(off)\n'),mv('CComponent* CTCInventoryTrade::GetMenuBranchFromDefIndex'),mv('#include "engine/CCountedPointer.h"\n'),mv('#include "engine/CGameDefinitionManager.h"\n'),mv('#include "engine/CThingBaseDef.h"\n')],['','+CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY']],top=8)
