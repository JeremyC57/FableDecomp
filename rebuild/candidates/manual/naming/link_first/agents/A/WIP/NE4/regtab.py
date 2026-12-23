"""regtab.py ROWS... : per row: self, which other rows carry the same name, which other names callers use for it, which differing copies exist, and whether its own code calls a name that no row has (CALLS.tsv)"""
import os,re,sys,glob
R='rebuild/candidates/manual/naming/link_first/name_risk/'; T=lambda f:[l.rstrip('\n').split('\t') for l in open(f,errors='replace')]
want=sys.argv[1:]; pend={}
for k in 'ITEM_LISTS_1 BANK_LISTS_1 ATMOS_1 EVENT_LISTS_1 ATMOS_2 BANK_CLASS_1'.split():
    p=os.environ['KEEP']+'/%s/HAND.tsv'%k
    for q in (T(p) if os.path.exists(p) else []):
        if len(q)>3 and q[0]==q[3]: pend[q[0]]=(k,q[2])
self={}
for q in T('rebuild/oracles/self_symbols.tsv'):
    if len(q)>1: self[q[0]]=q[1]
leaf={}
for f in glob.glob('rebuild/src/compiled/00/c*/*.cpp'):
    a=f[-12:-4]; m=re.search(r'^// Leaf: (\S+)',open(f,errors='replace').read(),re.M)
    if m and m[1].startswith('?'): leaf[a]=m[1]
S=lambda a:self.get(a) if (self.get(a) or '').startswith('?') else leaf.get(a) or self.get(a) or ''
byname={}
for a in set(self)|set(leaf): byname.setdefault(S(a),[]).append(a)
bind={}
for q in T('rebuild/oracles/reloc_bindings.tsv'):
    if len(q)>1: bind.setdefault(q[1],set()).add(q[0])
calls_to={}; calls_in={}
for q in T(R+'CALLS.tsv')[1:]:
    calls_to.setdefault(q[3],set()).add(q[1])
    for r in q[5].split(): calls_in.setdefault(r,set()).add((q[1],q[2],q[3]))
cop={q[1]:q for q in T(R+'COPIES.tsv')[1:]}
A=[];B=[]
for a in want:
    s=pend[a][1] if a in pend else S(a); sh=[x for x in byname.get(s,[]) if x!=a and not x.startswith('012')]; other={x for x in bind.get(a,set())|calls_to.get(a,set()) if x!=s and not x.startswith(('__eh','$'))}
    if a in pend: other={x for x in other if x!=S(a)}
    why=[]
    if sh: why.append('same name on %d other rows'%len(sh))
    if other: why.append('callers say: '+' ; '.join(sorted(other)[:3]))
    if a in calls_in: why.append('calls: '+' ; '.join('%s (row: %s)'%(x[0][:70],x[1][:60]) for x in sorted(calls_in[a])[:3]))
    if a in cop: why.append('copies differ: %s bytes, %s names'%(cop[a][2],cop[a][3]))
    (A if why else B).append((a,s,why,pend.get(a,('',))[0]))
print('GROUP 1',len(A)); [print(a,'|',s[:110],'|',' || '.join(w)[:420],'|',k) for a,s,w,k in A]
print('GROUP 2',len(B)); [print(a,s[:110],k) for a,s,w,k in B]
