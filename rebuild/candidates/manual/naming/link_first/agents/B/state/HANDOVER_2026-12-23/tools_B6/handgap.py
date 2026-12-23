"""handgap.py kNN OBJDIR .. : (env3) KIT.tsv binder pairs (owner, target) without a HAND.tsv line whose old name is still a symbol of the new object: the builder drops such a pair and leaves the row (B_SHARED_1, 2026-12-23).
The old name comes from relocations of HEAD's object at the target: census cache line `name TAB target`. Also binders of the old name in the cache whose row is an edited row of the kit but has neither a KIT nor a HAND line."""
import re,sys,os,glob,struct,collections
B='LANEROOT/p9_b6/'
def syms(p):
    d=open(p,'rb').read(); q,c=struct.unpack_from('<II',d,8); s=q+18*c; i=0; o=set()
    while i<c:
        r=d[q+18*i:q+18*i+18]; nm=r[:8]
        if nm[:4]==b'\0'*4: k=struct.unpack('<I',nm[4:])[0]; nm=d[s+k:d.index(b'\0',s+k)]
        o.add(nm.rstrip(b'\0').decode('latin1')); i+=1+r[17]
    return o
def cache(a):
    f=sorted(glob.glob(B+'census/cache/'+a+'.*.tsv'),key=os.path.getmtime); return [l.rstrip('\n').split('\t') for l in open(f[-1],encoding='utf-8')] if f else None
WR='--write' in sys.argv; k,O=sys.argv[1],sys.argv[2]; K=B+k+'/'
hand=collections.defaultdict(list)
for l in open(K+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3: hand[q[0]].append(q[1:4])
rows=sorted(os.path.basename(f)[:8] for f in glob.glob(K+'thin/*.cpp')); kp=collections.defaultdict(set)
for l in open(K+'KIT.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>6 and q[2]=='binder':
        for a in q[6].split(','): kp[a.strip()].add((q[0],q[5]))
selfs={x[2]:(x[0],x[1]) for a in hand for x in hand[a] if x[2]==a and x[0]!=x[1]}
gap=nc=0
for a in rows:
    p=f'{O}/{a}.new.obj' if os.path.exists(f'{O}/{a}.new.obj') else f'{O}/{a}.obj'
    if not os.path.exists(p): print('GAP',a,'no object'); gap+=1; continue
    ns=syms(p); c=cache(a)
    if c is None: nc+=1; print(a,'no census cache'); continue
    for q in c:
        if len(q)<2 or q[0]=='#' or len(q[1])!=8: continue
        X,t=q[0],q[1]; new={P for T,P in kp.get(a,()) if T==t and P!=X}|({selfs[t][1]} if t in selfs and selfs[t][0]==X else set())
        if not new or any(x[0]==X for x in hand[a]): continue
        an=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
        if X not in ns and an(X) in {an(P) for P in new}: continue
        if X in ns or any('?A0x' in P for P in new):
            if WR and len(new)==1 and X not in ns: open(K+'HAND.tsv','a').write('\t'.join([a,X,next(iter(new)),t])+'\n'); print('WROTE',a,t); continue
            gap+=1; print('GAP',a,t,X[:100],'->',sorted(new)[0][:100])   # an anonymous-namespace name has another hash in the builder's tree: its pair is dropped too
print('handgap',k,len(rows),'rows',gap,'gaps',nc,'without cache')
sys.exit(1 if gap else 0)
