"""copies.py SYM=ADDR .. : over the full set lp5 every copy of SYM: size, equal to Fable.exe at ADDR (bytes outside relocations), used (a symbol of the object refers to it)"""
import os,sys,struct,collections
from multiprocessing import Pool
S=os.environ['S']; src=open(S+'/keep/ED6/cmp3.py').read(); A=sys.argv[:]; sys.argv=['x']; exec(src[:src.index('\nimport re')])
E=open(next(p for p in (os.environ.get('FABLE_EXE') or '',S+'/Fable.exe',S+'/wine/Fable.exe') if p and os.path.exists(p)),'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(n)]
def rd(va,n):
    r=va-0x400000
    for vs,v,rs,rp in SEC:
        if v<=r<v+rs: return E[rp+r-v:rp+r-v+n]
Q=[x.rsplit('=',1) for x in A[1:]]
def one(p):
    b=open(p,'rb').read(); h=[(s,a) for s,a in Q if s.encode() in b]
    if not h: return []
    F=funcs(p); o=[]
    for s,a in h:
        if s not in F: continue
        sel,c,R=F[s]; m=set()
        for z,_ in R: m|=set(range(z,z+4))
        r=rd(int(a,16),len(c)); eq=all(c[i]==r[i] for i in range(len(c)) if i not in m)
        o.append((s,len(c),eq,any(x==s for _,x in [y for v in F.values() for y in v[2]]),sel,p[-12:-4]))
    return o
if __name__=='__main__':
    L=[os.path.join(d,f) for d,_,fs in os.walk(os.environ.get('OBJ') or S+'/lanes/LK2/lp5/obj') for f in fs if f.endswith('.obj')]; c=collections.defaultdict(set)
    with Pool(2) as P:
        for r in P.imap_unordered(one,L,64):
            for s,l,e,u,sel,a in r: c[s,l,e,u,sel].add(a)
    for (s,l,e,u,sel),v in sorted(c.items()): print(s[:60],l,'EQUAL' if e else 'DIFFERS','used' if u else 'unused','strong' if sel==1 else 'sel%d'%sel,len(v),' '.join(sorted(v)[:30]))
