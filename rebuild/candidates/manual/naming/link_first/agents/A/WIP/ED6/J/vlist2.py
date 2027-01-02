import sys,os; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
P={x[-12:-4]:x for x in open('w/J/cpps.txt').read().split()}
V=sorted(a for a,p in P.items() if re.search(r'/lib(vorbis|ogg)_',p)); O={}; D=collections.defaultdict(list)
def strong(a):
    b=open(S+'/lanes/LK2/lp5/obj/%s.obj'%a,'rb').read(); ps,nn=struct.unpack_from('<II',b,8); sel={}; F={}; i=0; st=ps+18*nn
    while i<nn:
        q=ps+18*i; v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,q+8)
        if c==3 and ax and v==0 and sc>0 and sc not in sel: sel[sc]=b[q+32]
        if c==2 and sc>0 and ty==0x20: x=b[q:q+8]; F[(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1')]=sc
        i+=1+ax
    return [f for f,s in F.items() if sel.get(s,0) in(0,1)]
th={}
for a in V:
    t=open(W+P[a],encoding='latin1').read(); m=re.search(r'#include "\.\./src/compiled/[^"]*_(\w{8})\.cpp"',t)
    if m: th[a]=m[1]; continue
    if not os.path.exists(S+'/lanes/LK2/lp5/obj/%s.obj'%a): print('no object',a); continue
    O[a]=Ob(S+'/lanes/LK2/lp5/obj/%s.obj'%a)
    for f in strong(a): D[f].append(a)
print(len(V),'rows',len(th),'thin',len([f for f in D if len(D[f])>1]),'functions strong in more than one object',len({a for f in D if len(D[f])>1 for a in D[f]}),'objects')
H=lambda u:{a for f in O[u].fn for a in T.get(f,()) if a in P and compare(O[u],f,a)[0]=='equal'}
for u in '00c8bb20 00c8c240 00c8b490 00c8ab70 00c8ae90 00c8bee0 00c8b770 00c8bf90 00c8c3e0 00c8c580'.split():
    if u in O: print(u,flags(u),len(O[u].fn),sorted(x[2:] for x in H(u)))
thin=dict(x.split('\t')[:2] for x in open('w/J/VLIST.tsv').read().splitlines())
left={f:[a for a in D[f] if a not in thin] for f in D}; 
for f,A in sorted(left.items()):
    if len(A)>1: print('stays double',f,A)
