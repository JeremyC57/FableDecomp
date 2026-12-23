"""baseline.py: one resumable pass over every row that holds a script copy and every home (COPIES.tsv part script). One cl at a time.
Log: ../tmp/baseline.log  (address, status, own function against retail). Stops when the set would pass 5 GB or free disk falls below 15 GB."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
import shutil
R=rows(); L=[]
for r in R:
    for a in [r[2]]+r[5].split():
        if a not in L: L.append(a)
L=list(dict.fromkeys(L))
q={}
for l in open(ROOT+'/rebuild/oracles/auto-re-candidates.tsv'):
    p=l.rstrip('\n').split('\t'); q[p[0].lower()]=(p[1],p[3])
lp=ME+'/tmp/baseline.log'; done={l.split('\t')[0] for l in open(lp)} if os.path.exists(lp) else set()
g=open(lp,'a',buffering=1); n=0; size=0
def own(a):
    t=source(a); m=re.search(r'^//\s*Leaf:\s*(\S+)',t,re.M)
    if not m: return 'NO_LEAF_LINE'
    f=funcs(opath(a)); l=m[1]; k=[x for x in f if x==l] or [x for x in f if l.endswith('?A0x') and x.startswith(l)]
    if not k: return 'LEAF_NOT_IN_OBJECT(funclet or static)' if 'funclet' in t else 'LEAF_NOT_IN_OBJECT'
    b=bytearray.fromhex(q[a][1]); x=f[k[0]]
    for o,*_ in x.rel: b[o:o+4]=b'\0\0\0\0'
    b=bytes(b).rstrip(b'\x90\xcc'); return 'match' if b==x.masked.rstrip(b'\x90\xcc') else 'DIFFERS %dv%d'%(x.n,len(b))
for a in L:
    if a in done: continue
    if a not in CAT: g.write(a+'\tNOT_IN_CATALOG\t\n'); continue
    r=build(a)
    try: o=own(a) if not r else ''
    except Exception as e: o='ERR '+repr(e)[:80]
    g.write('%s\t%s\t%s\n'%(a,'FAIL '+' '.join(r.split())[-300:] if r else 'ok',o)); n+=1
    if n==100 or n%200==0:
        d=ME+'/obj/head'; fs=os.listdir(d); size=sum(os.path.getsize(d+'/'+f) for f in fs); k=len([f for f in fs if f.endswith('.obj')])
        free=shutil.disk_usage(ME).free
        g.write('#\t%d objects\t%.0f MB, whole set about %.0f MB, free %.0f GB\n'%(k,size/1e6,size/1e6/k*len(L),free/1e9))
        if size/k*len(L)>5e9 or free<15e9: g.write('#STOP\tsize\t\n'); sys.exit(3)
g.write('#DONE\t%d\t\n'%len(L))
