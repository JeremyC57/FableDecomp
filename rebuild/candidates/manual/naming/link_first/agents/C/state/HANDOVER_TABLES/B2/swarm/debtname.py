"""debtname.py ROWS HEADOBJ NEWOBJ (run from a names pack folder, its env sourced): copies that differ from their home in Fable.exe, in the new objects, against HEAD's own copy of the row: SAME (bytes and relocation names),
NAMES (same bytes and places, other relocation names: gate step 5 counts it as new), OTHER / ABSENT. Last line DEBTNAME differing n SAME n NAMES n OTHER n ABSENT n"""
import sys,collections
import copyhome as C
from grade import *
from copyhome import *
rf,ho,no=sys.argv[1:4]; rows=open(rf).read().split(); import json
H=head(rows); N=new(sys.argv[4],rows); c=collections.Counter()
import re; na=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
for a in rows:
    A,B=C.fns(H[a]),C.fns(N[a])
    for s,v in B.items():
        h=C.hom(s)
        if not h or a in h: continue
        f=func(N[a],s)
        if any(retail(x,f)[0] for x in h): continue
        q=A.get(s); k='ABSENT'
        same=[t for t,w in A.items() if w[0]==v[0] and [z[:2] for z in w[1]]==[z[:2] for z in v[1]]]
        if q: k='SAME' if q[0]==v[0] and [(z[0],na(z[2])) for z in q[1]]==[(z[0],na(z[2])) for z in v[1]] else ('NAMES' if q[0]==v[0] else 'OTHER')
        elif same: k='RENAMED'
        c[k]+=1
        if k!='SAME': print(k,a,s[:110],'home',h, [(x[2][:60],y[2][:60]) for x,y in zip((q or A[same[0]] if same or q else (0,[]))[1],v[1]) if na(x[2])!=na(y[2])][:3])
print('DEBTNAME',dict(c))
