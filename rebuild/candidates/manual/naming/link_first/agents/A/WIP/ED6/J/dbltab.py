"""dbltab.py OUT : functions strong (no pick-any) in more than one unit at the head, state of every copy, used or not, origin in the PDBs, cure"""
import sys,os; A=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import pickle,glob
P={x[-12:-4]:x for x in open('w/J/cpps_now.txt').read().split()}; VK=S+'/lanes/ED2/work_C_VORBIS_2/obj/'; VF='w/V4/all/'
own={}
for a,p in P.items():
    f=VF+a+'.cpp' if os.path.exists(VF+a+'.cpp') else W+p
    m=re.search(r'#include "[^"]*src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',open(f,encoding='latin1').read())
    if m: own[a]=m[1]
def unit(a):
    while a in own: a=own[a]
    return a
ROWS=collections.defaultdict(list)
for a in P: ROWS[unit(a)].append(a)
src=collections.Counter(); OP={}
def op(u):
    for k,p in (('kit C_VORBIS_2',VK+u+'.new.obj'),('compiled now','w/J/hdobj/%s.obj'%u),('library, compiled now','w/V4/lib/%s.obj'%u),('29 December',S+'/lanes/LK2/lp5/obj/%s.obj'%u)):
        if os.path.exists(p): return k,p
    return 'none',None
def strong(p):
    b=open(p,'rb').read(); _,ns,_,ps,nn,_,_=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; sel={}; F=[]; i=0
    while i<nn:
        q=ps+18*i; v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,q+8)
        if c==3 and ax and v==0 and sc>0 and sc not in sel: sel[sc]=b[q+32]
        if c==2 and sc>0: F.append((q,sc))
        i+=1+ax
    for q,sc in F:
        h=20+40*(sc-1)
        if b[h:h+5]==b'.text' and sel.get(sc,0) in(0,1):
            x=b[q:q+8]; yield (x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1')
D=collections.defaultdict(set); no=[]
for u in ROWS:
    k,p=op(u); src[k]+=1; OP[u]=p
    if not p: no.append(u); continue
    for n in strong(p): D[n].add(u)
D={n:v for n,v in D.items() if len(v)>1}; print(len(P),'rows',len(ROWS),'units; objects',dict(src)); print('double',len(D),'functions in',len({u for v in D.values() for u in v}),'units'); open('w/J/noobj.txt','w').write('\n'.join(no))
O=pickle.load(open('w/J/PDBFILE.pkl','rb')); lib=lambda n,H:not pdb(n) and any('00be0000'<=h<'00cc8000' for h in H)
def pdb(n): return (O['FableWin.pdb'].get(n) or O['Ego_r.pdb'].get(n) or [None])[0]
def objs(n): return {x[0].lower() for k in O for x in O[k].get(n,())}
OB={}
def ob(u):
    if u not in OB:
        if len(OB)>500: OB.clear()
        OB[u]=Ob(OP[u])
    return OB[u]
def used(u,n):
    o=ob(u); L={LEAF.get(a) for a in ROWS[u]}-{None}; live={x for x in o.fn if x in L or any(x.startswith('?'+l+'@') for l in L)}; t=list(live)
    if not t: return '?'
    if n in live: return 'own row'
    while t:
        f=t.pop()
        for _,(x,w,s2,c),ty in o.code(f)[1]:
            if x in o.fn and x not in live: live.add(x); t.append(x)
    return 'used' if n in live else 'not used'
out=[]; c=collections.Counter(); c2=collections.Counter()
for n in sorted(D):
    H=sorted(T.get(ah(n),())); UH={unit(h) for h in H}; r=pdb(n); fo=objs(n); S1={}
    for u in sorted(D[n]):
        if u in UH: S1[u]=('home','own row'); continue
        try: R=[compare(ob(u),n,h)[0] for h in H]
        except KeyError: R=['?']
        S1[u]=('no home' if not H else 'equal' if 'equal' in R else R[0],used(u,n))
    st='no address' if not H else 'a copy differs' if any(x[0]=='differs' for x in S1.values()) else 'unknown target' if any(x[0] in('unknown','?') for x in S1.values()) else 'all equal'
    lk='library' if lib(n,H) else ''; kind='no address' if not H else lk or ('not in a PDB' if not r else 'compiler-written' if r[1]=='-' else 'header' if not r[1].lower().endswith(('.cpp','.c')) else 'cpp')
    cp=[u for u in S1 if S1[u][0]!='home']; same=0
    for u in cp:
        ho={x for a in ROWS[u] for x in objs(LEAF.get(a) or '')}|{x for a in ROWS[u] for x in ()}
        if fo&ho: same+=1
    us={S1[u][1] for u in cp}
    if kind=='cpp': cure='one unit (same original file)' if same==len(cp) else 'declaration in place of the copy' if same==0 else 'one unit for some, declaration for the others'
    elif kind in('header','compiler-written'): cure='shared inline form, pick-any everywhere'
    elif kind=='library': cure='library: one unit for each original file'
    elif kind=='no address': cure='name has no address'
    else: cure='origin not known'
    c[st]+=1; c2[cure,st]+=1
    out.append('\t'.join((n,' '.join(H),st,kind,cure,(r[0]+' '+r[1]+' %d'%r[2]) if r else '-','not used in any copy' if us=={'not used'} else 'used',' '.join('%s=%s/%s'%(u,)+() if 0 else '%s=%s/%s'%(u,*S1[u]) for u in S1))))
open(A[0],'w').write('function\thome\tstate\torigin\tcure\tPDB object, file, line\tuse\tunits\n'+'\n'.join(out)+'\n')
for k,v in c.most_common(): print(v,k)
print(); [print(v,*k,sep=' | ') for k,v in sorted(c2.items())]
