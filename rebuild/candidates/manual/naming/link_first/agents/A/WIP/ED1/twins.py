"""twins.py ADDR... : every function start in Fable.exe whose body is ADDR's (call displacements masked) and calls the same targets; with landed name and callers' landed names"""
import os,re,sys,glob,struct,bisect,collections
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); T=d[rp:rp+rs]; B=0x400000+va
src={int(f[-12:-4],16):f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp') if re.search('_[0-9a-f]{8}.cpp$',f)}; ks=sorted(src); SS={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[1] and q[0]!='address': SS[int(q[0],16)]=q[1]
def nm(a):
    if a in SS: return SS[a]
    m=re.search(r'// Leaf: (\S+)',open(src[a],errors='replace').read()) if a in src else None; return m[1] if m else '(no row)'
C=collections.defaultdict(list)
for i in range(len(T)-5):
    if T[i] in(0xe8,0xe9): C[B+i+5+struct.unpack_from('<i',T,i+1)[0]].append(B+i)
def body(a,L):
    b=bytearray(T[a-B:a-B+L]); t=[]
    i=0
    while i<L-4:
        if b[i]==0xe8:
            x=a+i+5+struct.unpack_from('<i',b,i+1)[0]
            if B<=x<B+len(T): t.append((i,x)); b[i+1:i+5]=b'\0\0\0\0'; i+=5; continue
        i+=1
    return bytes(b),tuple(t)
N=int(os.environ.get('LEN','0'))
for s in sys.argv[1:]:
    a=int(s,16); L=ks[bisect.bisect_right(ks,a)]-a
    while T[a-B+L-1] in(0xcc,0x90): L-=1
    L=N or L; b,t=body(a,L); print('##',s,'%d bytes, calls'%L,' '.join('%08x'%x for _,x in t)); i0,x0=t[0]
    for c in sorted(C[x0]):
        k=c-i0
        if body(k,L)==(b,t):
            cs=[]
            for q in C[k]:
                h=ks[bisect.bisect_right(ks,q)-1]; cs.append('%08x %s'%(h,nm(h)[:70]))
            print('  ','*' if k==a else ' ','%08x'%k,nm(k)[:30],'| callers:',cs)
