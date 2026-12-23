"""names.py: for every copy whose bytes equal the home: each relocation where the names differ -> the address retail holds there (Fable.exe), the landed row's / table's name of that address, and which side is wrong.
-> tmp/names.tsv"""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from rig import *
import collections
EXE=open(os.environ['FABLE_EXE'],'rb').read()
def rd(va): return struct.unpack_from('<I',EXE,va-0x400000)[0]
SELF={}
for l in open(ROOT+'/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>1 and q[1]: SELF[q[0].lower()]=q[1]
BND=collections.defaultdict(set);SYM=collections.defaultdict(set)
for l in open(ROOT+'/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q=l.split('\t'); BND[q[0]].add(q[1]);SYM[q[1]].add(q[0])
if __name__=='__main__':
    g=open(ME+'/tmp/names.tsv','w');g.write('function\thome\tholder\toffset\thome_name\tcopy_name\tretail\tlanded_name\twrong\n');K=collections.Counter();W=collections.Counter()
    for l in open(ME+'/tmp/copies.tsv').read().splitlines()[1:]:
        q=l.split('\t'); n,h,a=q[:3]
        if q[3]!='NAMES': continue
        x=funcs(opath(h))[n].rel;y=funcs(opath(a))[n].rel; side=set()
        for p,r in zip(x,y):
            if p==r: continue
            va=int(h,16)+p[0]; w=rd(va); t=(w+va+4)&0xffffffff if p[1]==20 else w
            t0=(t-p[3])&0xffffffff if p[1]!=20 else t
            s='%08x'%t0; L=SELF.get(s,''); 
            if L: c='copy' if p[2]==L else 'home' if r[2]==L else 'both'
            else:
                hb=s in BND[p[2]]; cb=s in BND[r[2]]; c='data/unlanded home=%d copy=%d'%(hb,cb)
            side.add(c); g.write('\t'.join([n,h,a,'%x'%p[0],p[2],r[2],s,L,c])+'\n')
        K[' '.join(sorted(side))]+=1
    print(K)
