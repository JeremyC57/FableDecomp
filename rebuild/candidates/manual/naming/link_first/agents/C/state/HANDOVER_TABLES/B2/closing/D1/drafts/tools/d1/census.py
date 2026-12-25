"""census.py KIT...: from the full census (one file a row: relocations and D = defined symbols): rows outside the kit that DEFINE a class table the kit writes (tables of the trial objects nv/vtp/KIT/n), a new own name, or an old own name of the kit; and every symbol whose defined copies the kit's strong own names meet"""
import os,sys,glob,re,struct,collections
S='SDIR'; L=S+'/lanes/CB3/'; C='SDIR/census/cache/'
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
D=collections.defaultdict(set); ref=collections.defaultdict(set); n=0; seen=set()
F={}
for f in os.scandir(C):
    if f.name[:8] not in F or f.stat().st_mtime>F[f.name[:8]].stat().st_mtime: F[f.name[:8]]=f
for f in F.values():
    a=f.name[:8]; n+=1; seen.add(a)
    for l in open(f.path,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if q[0]=='D': 
            if len(q)>1 and q[1][:1] in '?_': D[NA(q[1])].add(a)
        elif q[0][:1] in '?_' and len(q)>1: ref[NA(q[0])].add((a,q[1]))
print('census files',n,'rows',len(seen))
def defs(p):
    d=open(p,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; po,m=struct.unpack_from('<II',d,8); st=po+18*m; o={}; i=0; sel={}
    while i<m:
        b=d[po+18*i:po+18*i+18]; nm=(d[st+struct.unpack_from('<I',b,4)[0]:].split(b'\0',1)[0] if b[:4]==b'\0\0\0\0' else b[:8].rstrip(b'\0')).decode('latin1'); v,sc=struct.unpack_from('<Ih',b,8)
        if b[16]==3 and b[17] and sc>0 and v==0: sel[sc]=d[po+18*i+18+14]
        if b[16]==2 and sc>0: o[nm]=sel.get(sc)
        i+=1+b[17]
    return o
for K in sys.argv[1:]:
    I=L+'in/'+K+'/'; R=set(open(I+'rows.txt').read().split()); print('=====',K,len(R),'rows; without census',sorted(R-seen))
    T=collections.defaultdict(set); allD=collections.defaultdict(set)
    for r in R:
        for s,k in defs(L+f'nv/vtp/{K}/n/{r}.obj').items(): (T if s.startswith('??_7') else allD)[s].add((r,k))
    for t in sorted(T):
        o=D[NA(t)]-R; r_={x for x,_ in ref[NA(t)]}-R
        print('TABLE',t,'in kit',len(T[t]),'| outside define:',sorted(o),'| outside store only:',sorted(r_-o),'| addresses',sorted({y for _,y in ref[NA(t)]}))
    ow=[l.rstrip('\n').split('\t') for l in open(I+'HAND.tsv')][1:]; own=[(q[0],q[1],q[2]) for q in ow if q[0]==q[3]]
    leaf={}
    for r in R:
        m=re.search(r'^// Leaf:\s*(\S+)',open(I+'src/%s.cpp'%r).read(),re.M)
        if m: leaf[r]=m[1]
    for r,s in sorted(leaf.items()):
        o=D[NA(s)]-R; 
        if o: print('OWN',r,s[:120],'also defined outside:',len(o),sorted(o)[:60])
    for r,a,b in own:
        o=D[NA(a)]-R; q={x for x,_ in ref[NA(a)]}-R
        if o or q: print('OLD',r,a[:120],'outside define',sorted(o)[:40],'refer',sorted(q)[:40])
    ad=collections.defaultdict(set)
    for s,v in ref.items():
        for r,t in v:
            if s.startswith('??_7') and r in R: ad[t].add(s)
    if 'PHYS' in K: ad['0126616c']; ad['01266314']; ad['0125d2c4']; ad['01265f84']; ad['01265dfc']
    byad=collections.defaultdict(set)
    for s,v in ref.items():
        for r,t in v:
            if t in ad: byad[t].add((r,s))
    print('any ??_7 among D lines:',sum(1 for s in D if s.startswith('??_7')))
    for t in sorted(ad): print('ADDR',t,sorted(ad[t]),'in kit',len({r for r,_ in byad[t] if r in R}),'| outside:',sorted({(r,s) for r,s in byad[t] if r not in R}))
