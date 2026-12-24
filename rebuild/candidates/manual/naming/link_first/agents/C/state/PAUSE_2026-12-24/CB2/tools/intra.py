"""intra.py CMPDIR ROWFILE : symbols that two rows of one kit define, at least one strongly, where the rows are not the same unit (thin rows count as their unit). Trial objects <row>.new.obj."""
import sys,os,re,struct,collections,glob
D,R=sys.argv[1:3]; rows=open(R).read().split(); W=os.environ['W']
def unit(a):
    f=glob.glob(W+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))
    while f:
        m=re.search(r'#include "\.\./src/compiled/\S*_([0-9a-f]{8})\.cpp"',open(f[0],errors='replace').read())
        if not m: return a
        a=m.group(1); f=glob.glob(W+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))
    return a
def syms(p):
    d=open(p,'rb').read(); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns; sel={}; out={}; i=0; S=[]
    while i<ns:
        o=st+18*i; e=d[o:o+18]; v,sec,ty,sc,aux=struct.unpack_from('<IhHBB',e,8)
        n=e[:8].rstrip(b'\0').decode('latin1') if e[:4]!=b'\0\0\0\0' else d[stb+struct.unpack_from('<I',e,4)[0]:].split(b'\0',1)[0].decode('latin1')
        if sc==3 and aux and v==0 and sec>0: sel.setdefault(sec,d[o+18+14])
        if sc==2 and sec>0: S.append((n,sec))
        i+=1+aux
    for n,sec in S:
        ch,=struct.unpack_from('<I',d,20+40*(sec-1)+36); out[n]= sel.get(sec,0) if ch&0x1000 else 0
    return out
U={a:unit(a) for a in rows}; T=collections.defaultdict(dict)
for a in rows:
    p='%s/%s.new.obj'%(D,a)
    if not os.path.exists(p): print('no object',a); continue
    for n,s in syms(p).items(): T[n].setdefault(U[a],s)
bad=[(n,u) for n,u in T.items() if len(u)>1 and any(s in (0,1) for s in u.values())]
for n,u in bad: print('TWICE',n[:120],u)
print('intra',len(rows),'rows',len(bad),'double')
