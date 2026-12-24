import os; exec(open(os.environ['L']+'/gsd/base.py').read())
s=head('005b4eba')
for T in('CInventoryItemDef','CStockItemDef'):
    s,n=re.subn(r'template<> bool CDefClassBase::GetSubDef<%s>.*?\n}\n'%T,'',s,flags=re.S); assert n==1
s=s.replace('#include "engine/CTCShop.h"\n','#include "engine/CTCShop.h"\n#include "engine/CDefClassBase_GetSubDef.h"\n',1)
s=s.replace('#define FABLE_RETAIL_CLOTHING_DEFS\n','#define FABLE_RETAIL_CLOTHING_DEFS\n'+D('CSTOCKITEMDEF','CINVENTORYITEMDEF_STATGETTYPENAME','CINVENTORYITEMDEF_TYPENAME_INLINE'),1)
open(g('005b4eba'),'w').write(s)
