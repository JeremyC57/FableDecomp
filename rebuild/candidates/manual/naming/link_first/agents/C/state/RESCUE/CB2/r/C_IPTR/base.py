"""base.py ROW.. : the second way, for rows whose own model of CThing has members the shared header lacks: the row keeps its model, but the model derives from the shared CBaseObject as the class does (first pad 8 bytes shorter).
Writes hand/ROW.cpp from HEAD's text; prints rows where no model has that form."""
import re,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_IPTR/'
N='CThing CThingPhysical CThingGameObject CThingObject CThingBuilding CThingSoundEmitter CThingCreatureBase CThingAICreature CThingPlayerCreature'.split()
post={}
for l in open(R+'post.tsv'):
    q=l.rstrip('\n').split('\t'); post.setdefault(q[0],[]).append(q[1:3])
for a in sys.argv[1:]:
    t=open(S+'lanes/CB2/r/C_IPFAM/head/%s.cpp'%a,errors='replace').read(); d=[]
    for n in N:
        m=re.search(r'(?m)^[ \t]*(class|struct) %s( : public CThingAnimatable)?\s*\{'%n,t)
        if not m: continue
        p=re.compile(r'unsigned char\s+(_pad\w*)\[(0x[0-9a-fA-F]+)( - 0x[0-9a-fA-F]+)?\]').search(t,m.end()); e=t.find('\n};',m.end())
        if not p or p.start()>e or re.search(r'virtual|^\s*(?!.*[();])\w[\w *]*\s\w+;',t[m.end():p.start()],re.M): print(a,n,'other form'); continue
        t=t[:p.start()]+'unsigned char %s[%s - 0x08%s]'%(p[1],p[2],p[3] or '')+t[p.end():]; t=t[:m.start()]+'%s %s : public CBaseObject {'%(m[1],n)+t[m.end():]; d.append(n)
    if d:
        k=re.search(r'(?m)^[ \t]*(class|struct) (%s) : public CBaseObject'%'|'.join(d),t).start()
        t=t[:k]+('#define FABLE_RETAIL_BASE_OBJECT\n' if '#define FABLE_RETAIL_BASE_OBJECT\n' not in t else '')+'#include "engine/CBaseObject.h"\n'+t[k:]
    for o,w in post.get(a,[]):
        if o in t: t=t.replace(o,w)
    open(R+'hand/%s.cpp'%a,'w').write(t); print(a,'base',' '.join(d))
