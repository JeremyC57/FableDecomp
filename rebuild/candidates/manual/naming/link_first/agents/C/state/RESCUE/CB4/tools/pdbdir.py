"""pdbdir.py KIT : direction check (model: CB2's pdbdir.py) of every changed own name and callee / data name of a kit against the three PDB name sets.
Compiled pairs: b/KIT/_work/obj (stage as built) when there, else q/ROW.h.obj against q/ROW.n.obj. WRONG WAY? = the old name is in a PDB, the new one in none."""
import sys,os,pickle,glob,re
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4'; G='/home/user/FableDecomp/ghidra_out/'; LT=S+'/wt_cb4_t/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']; sys.dont_write_bytecode=True
import decl_check as DC
from objeq_rename import N
PDB=[]
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'):
    PDB.append({N(t) for l in open(G+f,errors='replace') if l[0]!='#' for t in l.rstrip('\n').split('\t') if t[:1] in '?_@'})
sets=lambda n:''.join('RWD'[i] if N(n) in s else '-' for i,s in enumerate(PDB))
P=pickle.load(open(sorted(glob.glob(L+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
def secs(o):
    s,y=DC.read(o); return {(k[1],k[2] if isinstance(k[2],str) else str(k[2])):(s[i]['raw'],[(r[0],r[2],y[r[1]]['name']) for r in s[i]['rel']]) for k,i in DC._key(s).items()}
code=lambda f:re.sub(r'\s+','',re.sub(r'//[^\n]*','',open(f,errors='replace').read()))
import subprocess,bisect
def QK(a,K):          # the newest trial objects of the row's present draft text: qk/*/c first, then q
    d=code(f'{L}/in/{K}/src/{a}.cpp'); c=[x for x in glob.glob(f'{L}/qk/*/c/{a}.n.obj')+[f'{L}/q/{a}.n.obj'] if os.path.exists(x) and os.path.exists(x[:-6]+'.cpp') and code(x[:-6]+'.cpp')==d]
    n=max(c,key=os.path.getmtime) if c else f'{L}/q/{a}.n.obj'; h=[x for x in (n[:-6]+'.h.obj',f'{L}/q/{a}.h.obj') if os.path.exists(x)]
    return (h[0] if h else f'{L}/q/{a}.h.obj'),n
AL=sorted(set().union(*PDB))
def ok(n): 
    r=subprocess.run(['llvm-undname',n],capture_output=True,text=True); return 'error' not in (r.stdout+r.stderr).lower()
def qual(n):          # the function and class part of a mangled name, up to the access letter: the first `@@` where the qualified name is complete
    i=n.find('@@')
    while i>=0:
        if ok(n[:i+2].replace('?A0x@','?A0x00000000@')+('YAXXZ' if n[:3] not in('??0','??1') and n[:3]!='??_' else 'QAE@XZ')): return n[:i+2]
        i=n.find('@@',i+1)
def like(n):          # PDB names with the same function and class part
    q=qual(N(n)) if n[:1]=='?' else None
    if not q: return q,[]
    i=bisect.bisect_left(AL,q); o=[]
    while i<len(AL) and AL[i].startswith(q): o.append(AL[i]); i+=1
    return q,o
FAM={}               # (function part, class template name) -> access letters of the PDB names
def fam(q):
    m=re.match(r'^\?(\?[0-9A-Z_]{1,2}|[A-Za-z_]\w*@)\?\$(\w+)@',q); return m and (m[1],m[2])
for x in AL:
    f=fam(x)
    if f:
        m=re.search(r'@@([A-Z])([A-Z])([A-Z])(?=[A-Z_?@])',x[::1])   # refined below for the asked ones
        FAM.setdefault(f,[]).append(x)
def acc(n,q): return n[len(q):][:2 if n[len(q):][:1] in 'STCDKL' else 3]
for K in sys.argv[1:]:
    rows=open(f'{L}/in/{K}/rows.txt').read().split(); O=f'{L}/b/{K}/_work/obj'; blt=os.path.isdir(O); C=set(); KEPT=set(); bad=[]
    nm=dict(l.split('=',1) for l in open(f'{L}/in/{K}/names.txt').read().split('\n') if '=' in l) if os.path.exists(f'{L}/in/{K}/names.txt') else {}
    for a in rows:
        h,n=(f'{O}/{a}.head.obj',f'{O}/{a}.new.obj') if blt else QK(a,K)
        if not os.path.exists(n) or not os.path.exists(h): bad.append(a+' no object'); continue
        if not blt and code(n[:-6]+'.cpp')!=code(f'{L}/in/{K}/src/{a}.cpp'): bad.append(a+' older draft')
        A,B=secs(h),secs(n); old=P.get(a+'#self') or ''; T={N(x):t for x,t in P.get(a) or []}
        m=[(k,v) for k,v in A.items() if k[0].startswith('.text') and (N(k[1])==N(old) or k[1]==old)]
        if not m: bad.append(a+' head self not found'); continue
        k0,m=m[0]; c=[(k,v) for k,v in B.items() if k[0].startswith('.text') and v[0]==m[0] and [x[:2] for x in v[1]]==[x[:2] for x in m[1]]] or [(k,v) for k,v in B.items() if k[0].startswith('.text') and len(v[0])==len(m[0]) and [x[:2] for x in v[1]]==[x[:2] for x in m[1]]]
        if not c: bad.append(a+' own function not found'); continue
        want=nm.get(a); pick=[x for x in c if want and N(x[0][1])==N(want)] or [x for x in c if N(x[0][1])==N(k0[1])] or c
        if len(pick)>1: bad.append(a+' several: '+' '.join(x[0][1][:50] for x in pick))
        k1,v=pick[0]
        if N(k1[1])!=N(k0[1]): C.add((a,a,k0[1],k1[1]))
        else: KEPT.add((a,a,k1[1]))
        for x,y in zip(m[1],v[1]):
            if N(x[2])!=N(y[2]): C.add((a,T.get(N(x[2]),'?'),x[2],y[2]))
    c={}
    for a,t,o,n in sorted(C):
        so,sn=sets(o),sets(n); k=('old in PDB' if so!='---' else 'old not')+' / '+('new in PDB' if sn!='---' else 'new not'); c[k]=c.get(k,0)+1; hm=(P.get(t+'#self') or '')[:150]
        if so!='---' and sn=='---': print('WRONG WAY?',K,a,'->',t,so,o[:200],'=>',n[:200],'| home',hm)
        elif so!='---' and sn!='---': print('both',K,a,'->',t,so,o[:150],'=>',sn,n[:150],'| home',hm)
    seen={}
    for a,t,o,n in sorted(C):
        if sets(n)=='---': seen.setdefault((t,n),[]).append(a)
    for a,t,n in KEPT:
        if sets(n)=='---': seen.setdefault((t,n),[]).append(a+'(own name as at HEAD)')
    hit=0
    for (t,n),r in sorted(seen.items()):
        q,l=like(n)
        f=fam(N(n)) if q else None
        if f and f in FAM and not l:
            A={}
            for x in FAM[f][:60]:
                qx=qual(x)
                if qx: A[acc(x,qx)]=A.get(acc(x,qx),0)+1
            me=acc(N(n),q)
            if A and me not in A: print('OTHER ACCESS',K,t,'rows',' '.join(r[:4]),me,'PDB names of the same member of the same template:',A,n[:200])
        if q is None and n[:1]=='?': print('NO SPLIT',K,t,n[:200])
        if l: hit+=1; print('OTHER SIGNATURE',K,t,'rows',' '.join(r[:4]),'\n     new',n[len(q):][:230],'of',q[:160],*['\n     '+sets(x)+' '+x[len(q):][:230] for x in l[:5]])
    print('==',K,'names in no PDB',len(seen),'with a PDB name of the same function and class',hit)
    print('==',K,'built' if blt else 'q',len(rows),'rows',len(C),'changes',c,'| notes:',bad)
