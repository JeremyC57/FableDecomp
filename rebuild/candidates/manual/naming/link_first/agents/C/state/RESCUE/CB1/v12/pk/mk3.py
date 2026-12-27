"""mk3.py: rows of the list family 3: the slot homes of the 14 tables with a stand-in name, and the rows of C_PKTABLES_3; R1's kit of each; claim state from C_PKTABLES_3.rows"""
import os,sys,glob,re,subprocess,collections
sys.path.insert(0,os.environ['L']+'/t'); from lib import *
L=os.environ['L']; R=os.environ['S']+'/r2/R1/'
N={'012b51f0':17,'012b7ce8':17,'012b7fd0':17}
T='012b4268 012b42b0 012b42f8 012b4460 012b4510 012b45e8 012b4b48 012b4cc0 012b5180 012b51f0 012b5328 012b5578 012b7ce8 012b7fd0'.split()
sl=collections.OrderedDict()
for t in T:
    for i in range(N.get(t,18)): sl.setdefault('%08x'%dw(int(t,16)+4*i),[]).append((t,i))
k3=set(open(L+'/claims_libpk/C_PKTABLES_3.rows').read().split())
self_={l.split('\t')[0]:l.split('\t')[1] for l in open(sorted(glob.glob(L+'/v12/kt/head_*'))[0]+'/rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
r1={f[-12:-4]:f for f in glob.glob(R+'tree/rebuild/src/compiled/*/*/*.cpp')}
kit=collections.defaultdict(str)
for l in open(R+'KITS.tsv'):
    q=l.rstrip('\n').split('\t')
    for x in q:
        for a in re.findall(r'\b0[0-9a-f]{7}\b',x): kit[a]+=q[0]+' '
H=sorted(glob.glob(L+'/v12/kt/head_*'))[0]
def leaf(f): m=re.search(r'// Leaf:\s*(\S+)',open(f,errors='replace').read()); return m[1] if m else None
out=[]
for a in sorted(set(sl)|k3):
    f=r1.get(a); h=glob.glob(H+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))
    old=self_.get(a) or (h and leaf(h[0])) or '-'; new=leaf(f) if f else '-'
    ch=f and h and open(f,errors='replace').read().replace('\r','')!=open(h[0],errors='replace').read().replace('\r','')
    out.append((a,'K3' if a in k3 else '-',','.join('%s:%d'%x for x in sl.get(a,[])),'same' if old==new else 'REN',('edit' if ch else 'noedit') if f else 'noR1',kit[a].strip(),old,new or '-'))
for o in out: print('\t'.join(o))
