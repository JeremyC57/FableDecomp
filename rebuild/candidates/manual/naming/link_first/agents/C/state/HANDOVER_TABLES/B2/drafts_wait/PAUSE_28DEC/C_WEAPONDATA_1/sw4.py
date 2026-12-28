import sys; sys.path.insert(0,'$S/lanes/CD2/lt/w'); import sweep; from sweep import *
T='std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(item->GetInventoryCategory()))->UpdateItemStatsForThing(thing);\n'
T2='long ident = item->GetInventoryCategory();\n std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(ident))->UpdateItemStatsForThing(thing);\n'
M='typedef CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> > M;\n'
G=M+'ETCInterfaceType type=(ETCInterfaceType)0x1A; const M* map=&thing.Components; M::const_iterator it=map->LowerBound(type); item=(CTCInventoryItem*)((it==map->end()||%s<it->first)?map->end():it)->second;}\n'
I='CTCInventoryItem* item=0;\n'; TI='TCI_INVENTORY_ITEM'
C={ 'hand':I+'if(thing.UsingComponents.test(0x1A)){'+G%'(ETCInterfaceType)0x1A'+T,
 'hand_type':I+'if(thing.UsingComponents.test(0x1A)){'+G%'type'+T,
 'hand_ident':I+'if(thing.UsingComponents.test(0x1A)){'+G%'(ETCInterfaceType)0x1A'+T2,
 'hand_type_ident':I+'if(thing.UsingComponents.test(0x1A)){'+G%'type'+T2,
 'getref':I+'if(thing.HasTC(%s)) item=(CTCInventoryItem*)&thing.GetTC(%s);\n'%(TI,TI)+T,
 'getref_ident':I+'if(thing.HasTC(%s)) item=(CTCInventoryItem*)&thing.GetTC(%s);\n'%(TI,TI)+T2,
 'peek_ident':'const '+I+'thing.PeekTC(&item);\n'+T2,
 'get_nonconst':I+'const_cast<CThing&>(thing).GetTC(&item);\n'+T,
 'get_nonconst_ident':I+'const_cast<CThing&>(thing).GetTC(&item);\n'+T2,
}
n=950
for q in list(C):
    if q[:4]!='hand': C.pop(q)
C['hand_long']=I+'long w=0x1A; if(thing.UsingComponents.test(w)){'+(G%'w').replace('(ETCInterfaceType)0x1A','(ETCInterfaceType)w')+T
sweep.pre=sweep.pre.replace('#include "fable_string.h"','#include "fable_string.h"\n#define protected public',1)
for sw in [()]:
  for k,b in C.items():
    n+=1; sweep.B[k]=b; print(sw,k,one(sw,k,'/O2 /Oy',str(n)),flush=True)
