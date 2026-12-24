import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
M='+CTHING_HASTC_MATERIALISED'; PR='#pragma optimize("s", on)\n'
top=[(PR,''),('#include "fable_string.h"',PR+'#include "fable_string.h"')]
A=[('        const CTCInventoryItem* ptc_item = 0;\n',''),('    CDefPointer<const CHeroTitleDef> title_def;\n','    CDefPointer<const CHeroTitleDef> title_def;\n    const CTCInventoryItem* ptc_item = 0;\n')]
sweep('005bf654',[['',M,'+CTHING_HASTC_FORCEINLINE'],['',top],['',A,('        const CTCInventoryItem* ptc_item = 0;\n','        CTCInventoryItem* ptc_item = 0;\n'),('item.PeekTC(&ptc_item)','item.PeekTC(TCI_INVENTORY_ITEM, &ptc_item)'),
 ('        item.PeekTC(&ptc_item);\n','        const CThing* thing = &item;\n        thing->PeekTC(&ptc_item);\n')],['',('CTHING_GETTC_EXPANDED','X_X')]],top=8)
