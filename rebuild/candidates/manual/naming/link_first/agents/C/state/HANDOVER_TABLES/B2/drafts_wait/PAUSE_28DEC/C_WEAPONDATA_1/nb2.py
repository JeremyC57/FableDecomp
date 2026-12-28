import sys; sys.path.insert(0,'$S/lanes/CD2/lt/w'); import sweep,itertools; from sweep import *
N='void NInventory::CTCInventoryBase::RemoveItemFromInventory(long a, long b)\n{\n%s}\n'
sweep.pre=sweep.pre.replace('#include "fable_string.h"','#define protected public\n#include "fable_string.h"',1)
P={'begin':'Sink(Categories.begin());\n','end':'Sink(Categories.end());\n','pred':'CIsInventoryCategory p(a); SinkP(p);\n','peek':'const CTCInventoryItem* q=0; Th->PeekTC(&q); SinkI(q);\n','has':'if(Th->HasTC((ETCInterfaceType)a)) SinkI(0);\n','mapend':'Sink((void*)Th->Components.end());\n'}
p0=sweep.pre; n=1300
for k in range(1,7):
  for c in itertools.combinations(P,k):
    if k not in(1,2,5,6) : continue
    n+=1; sweep.pre=p0+'extern const CThing* Th; void Sink(const void*); void SinkP(NInventory::CIsInventoryCategory&); void SinkI(const CTCInventoryItem*);\n#pragma optimize("s", on)\n'+N%''.join(P[x] for x in c)
    print(c,one((),'f1','/O2 /Oy',str(n)),flush=True)
