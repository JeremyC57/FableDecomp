"""left.py KIT STAGE|OBJDIR [obj] : per address of KIT in ADDR.tsv: rows whose object (compiled from STAGE, or read from OBJDIR/ROW.obj) still holds an old name of the address, or holds no wanted name at all. Reads ADDR.tsv, not dec.pkl."""
import sys
from grade import *
from prove import read
kit,st=sys.argv[1:3]; A=[l.rstrip('\n').split('\t') for l in open(HERE+'ADDR.tsv',encoding='utf-8') if l.count('\t')>8]
A=[q for q in A if q[9]==kit]; rows=sorted({r for q in A for r in q[5].split()}|{r for q in A for r in q[6].split() if r!='-'})
O={r:read(st+'/%s.obj'%r) for r in rows if os.path.exists(st+'/%s.obj'%r)} if len(sys.argv)>3 else {r:x['secs'] for r,x in new(st,[r for r in rows if os.path.exists(st+'/'+src(r))]).items()}
def syms(s): return {n for nm,raw,rel,sy,cd in s for n,v,c in sy}|{z for nm,raw,rel,sy,cd in s for o,t,z in rel}
Y={r:({nn(x) for x in syms(s)} if s else None) for r,s in O.items()}; c=0
for q in A:
    for r in q[5].split():
        if r not in Y: print(q[0],r,'NO OBJECT'); c+=1; continue
        if Y[r] is None: print(q[0],r,'NOT COMPILED'); c+=1; continue
        w=nn(q[2]); old=[o for o in q[4].split(' | ') if nn(o) in Y[r] and nn(o)!=w and o[:1] in '?_@$']
        if w not in Y[r] and ge(w) not in {ge(x) for x in Y[r]}: print(q[0],r,'WANT',q[2][:150],'| old there:',' '.join(old)[:150]); c+=1
        elif old: print(q[0],r,'OLD STILL',' '.join(old)[:200]); c+=1
print(kit,'addresses',len(A),'rows',len(rows),'open',c)
