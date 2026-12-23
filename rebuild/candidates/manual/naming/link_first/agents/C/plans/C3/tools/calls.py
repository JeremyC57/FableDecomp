"""calls.py ADDR..: direct callers (landed rows' retail bytes) and callees of an address, with the callers' leaf names."""
import sys,struct,collections,os,bisect
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import ov
def index():
    I=collections.defaultdict(set); ks=set(ov.rb)
    for a,b in ov.rb.items():
        va=int(a,16)
        for i in range(len(b)-4):
            if b[i] in (0xe8,0xe9):
                t='%08x'%((va+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff)
                if t in ks and t!=a: I[t].add(a)
    return I
if __name__=='__main__':
    I=index()
    for a in sys.argv[1:]:
        print(a,'callers',len(I[a]),[(c,ov.leaf(c,ov.W)[:70]) for c in sorted(I[a])[:9] if c in ov.ent]); print('     callees',[(c,ov.leaf(c,ov.W)[:70]) for c in sorted(k for k in I if a in I[k])][:6])
