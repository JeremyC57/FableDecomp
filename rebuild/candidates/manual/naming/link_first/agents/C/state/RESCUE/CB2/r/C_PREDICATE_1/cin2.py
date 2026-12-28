# cin2.py : cin.py plus CDragonGate (one-term predicate, landed 0x00CDF430) as the neighbour that names the table of CIsThingAlive
from cin import *
DG='#define FABLE_RETAIL_DRAGON_GATE_MAIN_PASS33\n#include "engine/CPersonalScript_GlobalThingsScript.h"\n'
REFD='CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *GetDragonGateAllocator())(NScript::CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&) { return &NScript::CPersonalScript_GlobalThingsScript::CDragonGate::Alloc; }\n'
def cd(pos='first',cinema=1,**k):
    t=cin(**k); t=one(t,'#include "engine/CEmptyData.h"\n','#include "engine/CEmptyData.h"\n#include "engine/CQ_SunnyvaleMasterData.h"\n'+DG)
    g='CinemaAllocator GetCinemaManAllocator()'; i=t.index(g); j=t.index('\n',i)+1
    t=t[:i]+REFD+t[i:] if pos=='first' else t[:j]+REFD+t[j:]
    return t if cinema else t.replace(t[t.index(g):t.index('\n',t.index(g))+1],'')
if __name__=='__main__':
    V={}
    for p in('first','last'):
        for n,k in {'':{},'da':dict(da=1),'w':dict(walker=1),'wda':dict(walker=1,da=1),'noct':dict(ct=0),'w_noct':dict(walker=1,ct=0),'ca':dict(ca=1)}.items(): V['%s_%s'%(p,n)]=cd(p,**k)
    crep([(n,t,F0) for n,t in V.items()])
