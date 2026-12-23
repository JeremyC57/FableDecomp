import sys; sys.path.insert(0,sys.argv[0].rsplit('/',1)[0])
from pe import *
C=calls()
claims={l.split()[0] for l in open(S+'/p7_inflight/GEN5.txt') if l.strip()}
BC={}
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>2: BC.setdefault(p[1],[]).append((p[0],p[2]))
T=[]
for l in open(L+'/lists.tsv'):
    r=l.rstrip('\n').split('\t'); t,kind=r[0],r[1]; g=r[6]; st=r[20].split(); gi=int(g,16); dt=None
    for i in range(24):
        b=rd(gi+i,5)
        if b[0]==0xe8: dt='%08x'%(gi+i+5+struct.unpack('<i',b[1:])[0]); break
    tier=kind if kind=='abs' else ('final' if rd(int(dt,16),2)==b'\x6a\xff' else 'mid')
    T.append(dict(t=t,tier=tier,g=g,dt=dt,st=st,slots=r[2:20]))
def callers(a): return sorted({(fn(x),'c' if o==0xe8 else 'j') for x,o in C.get(int(a,16),[])})
