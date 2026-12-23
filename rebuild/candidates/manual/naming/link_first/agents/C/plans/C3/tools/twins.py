"""twins.py: container members of my range with a byte twin (same bytes once call displacements are resolved to targets) within the same unit's reach. For each candidate address:
every other catalogued or self_symbols address in +-0x3000 whose resolved code is equal."""
import sys,os,re; H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H]
from work import *
SS={r['address']:r['symbol'] for r in tsv(W+'/rebuild/oracles/self_symbols.tsv')}
def code(a):
    n=len(ov.rb[a]) if a in ov.rb else 0; b=ov.rb[a] if n else b''; o=bytearray(b); t=[]; i=0
    for m in re.finditer(rb'[\xe8\xe9]',b):
        k=m.start()
        if k+5<=n:
            d=(int(a,16)+k+5+int.from_bytes(b[k+1:k+5],'little',signed=True))&0xffffffff
            if 0x401000<=d<0x1230000: t.append((k,d)); o[k+1:k+5]=b'\0\0\0\0'
    return bytes(o),tuple(t)
if __name__=='__main__':
    A=sorted(ov.rb); 
    for a in sys.argv[1:]:
        c=code(a); v=int(a,16); T2=[x for x in A if x!=a and abs(int(x,16)-v)<0x6000 and code(x)==c]
        print(a,len(c[0]),['%08x'%d for _,d in c[1]],(FIN.get(a) or '?')[:75]); [print('   twin',x,(FIN.get(x) or '-')[:110]) for x in T2]
