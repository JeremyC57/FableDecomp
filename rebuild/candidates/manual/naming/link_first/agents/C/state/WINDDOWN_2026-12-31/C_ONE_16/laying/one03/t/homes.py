"""homes.py OBJ... | homes.py --kit FOLDER [KIT]: every function in the objects that has a home in HEAD by ANY record (self_symbols, reloc_bindings, first Leaf line of a landed source, link_order_first): bytes against the homes; prints those that differ.
copies.py of the drafts did not know homes that only a Leaf line names (first case 0x005943A2, C_GSITAB_1 2026-12-27).
--kit: the drafts v12/FOLDER/obj of FOLDER/all.lst; a copy is a STOP unless HEAD's object of the same row (FOLDER/obj_old) has the same differing copy, or
k/KIT/kitfiles/PK_DEBT.tsv or k/KIT/harm/DIFFCOPY_REF.tsv names it for the row. Exit 1 on a STOP or when an object is missing."""
import os,re,sys,glob,json
L=os.environ['L']; sys.path.insert(0,L+'/v12/one03/t')
from lib import *
from neqx import read
import cmpx
H=sorted(glob.glob(L+'/v12/one03/kt/head_*'))[0]; c=os.environ['S']+'/cb1tmp/leafidx_'+os.path.basename(H)+'.json'
if not os.path.exists(c):
    I={}
    for f in glob.glob(H+'/rebuild/src/compiled/*/*/*.cpp'):
        m=re.search(rb'^// Leaf: *(\S+)',open(f,'rb').read(6000),re.M); a=re.search(r'_([0-9a-f]{8})\.cpp$',f)
        if m and a: I.setdefault(m[1].decode('latin-1'),[]).append(a[1])
    for l in open(H+'/rebuild/oracles/link_order_first.tsv'):
        q=l.split('\t')
        if len(q)>2 and re.fullmatch('[0-9a-f]{8}',q[0]) and q[0] not in I.setdefault(q[2],[]): I[q[2]].append(q[0])
    for l in open(H+'/rebuild/oracles/self_symbols.tsv'):
        q=l.split('\t')
        if len(q)>1 and q[0] not in I.setdefault(q[1],[]): I[q[1]].append(q[0])
    json.dump(I,open(c,'w'))
I=json.load(open(c)); t,_=bind(); g=lambda n:n.replace('??_E','??_G',1)
def diffs(p):
    S,Y=read(p); out={}
    ref={x for s in (S.values() if isinstance(S,dict) else S) if len(s)>2 and not s[0].startswith('.debug') for _,x,_ in s[2]}
    for y in Y:
        if y[2]<=0 or y[3] not in(2,3) or not S[y[2]][0].startswith('.text') or y[0].startswith(('.text','$')) or '?A0x' in y[0]: continue
        h=set(I.get(y[0],[]))|set(I.get(g(y[0]),[]))|set(t.get(y[0]) or ())
        r=[(x,cmpx.cmpr(x,p,y[0])) for x in sorted(h)]
        if r and not any(q[1][0]=='EQUAL' for q in r): out[y[0]]=(r[:3],'used' if y[0] in ref else 'unused')
    return out
if sys.argv[1]!='--kit':
    n=0
    for p in sys.argv[1:]:
        for s,(r,u) in diffs(p).items(): n+=1; print(os.path.basename(p)[:8],'DIFFERS',s[:120],r,u)
    print('#',len(sys.argv)-1,'objects,',n,'copies differ from every home'); sys.exit()
F=L+'/v12/'+sys.argv[2]; K=sys.argv[3] if len(sys.argv)>3 else ''; ok=set(); stop=n=0
# a home row that stands in the kit counts under its new Leaf name, not under HEAD's (main 2026-12-28, 006be870 in C_NR401_1); it still stops on a differing copy under the new name
NL={}
for a in open(F+'/all.lst').read().split():
    m=re.search(r'^// Leaf: *(\S+)',open(F+'/src/%s.cpp'%a,encoding='latin-1').read(6000),re.M)
    if m: NL[a]=m[1]
for x,s in NL.items():
    for T in (I,t):
        for k in [k for k in T if k!=s and x in T[k]]: T[k]=type(T[k])(z for z in T[k] if z!=x)
    if x not in I.setdefault(s,[]): I[s].append(x)
for f,a,s in ((L+'/k/%s/kitfiles/PK_DEBT.tsv'%K,0,1),(L+'/k/%s/harm/DIFFCOPY_REF.tsv'%K,1,2)):
    if K and os.path.exists(f): ok|={(q[a].lower().replace('0x',''),q[s]) for q in (l.rstrip('\n').split('\t') for l in open(f)) if len(q)>s}
hd={tuple(l.rstrip('\n').split('\t')[:2]) for l in open(L+'/k/%s/HEAD_DIFFERS.tsv'%K)} if K and os.path.exists(L+'/k/%s/HEAD_DIFFERS.tsv'%K) else set()   # row, name: main's rule for 004f9df8, both sizes stand in the README
for a in open(F+'/all.lst').read().split():
    p=F+'/obj/%s.obj'%a; o=F+'/obj_old/%s.obj'%a
    if not os.path.exists(p): stop+=1; print('STOP',a,'no draft object'); continue
    D=diffs(p); O=diffs(o) if D and os.path.exists(o) else {}
    for s,(r,u) in D.items():
        n+=1; w='at HEAD too' if O.get(s) and O[s][0]==r else 'named in the kit' if (a,s) in ok else ''
        if not w and O.get(s) and (a,s) in hd: w='HEAD has another differing copy; HEAD_DIFFERS.tsv of the kit'
        if not w: stop+=1
        print('STOP' if not w else 'known',a,s[:120],r,u,w)
print('# %s %d objects, %d copies differ from every home, %d to cure'%(sys.argv[2],len(open(F+'/all.lst').read().split()),n,stop)); sys.exit(1 if stop else 0)
