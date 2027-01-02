"""m1.py OUT [UNITLIST] : every function of every landed object that has an address in Fable.exe, compared with it (bytes, call targets).
Reads w/M/units.tsv (stored object or w/M/new). Writes OUT.copies.tsv (every copy that is not equal), OUT.def.pkl (who defines which external name, with its state), OUT.num.txt"""
import sys,os,pickle,time; A=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import hashlib
t0=time.time(); OB=os.environ.get('NEWDIR','w/M/new'); UN={}; THIN=collections.defaultdict(list)
for l in open(os.environ.get('UNITS','w/M/units.tsv')):
    a,k,x=l.rstrip('\n').split('\t')
    if k=='thin': THIN[x].append(a)
    else: UN[a]=x if k=='have' else OB+'/%s.obj'%a
up={a:u for u,L in THIN.items() for a in L}
for a,u in list(up.items()):        # a thin row of a thin row
    while u in up: u=up[u]
    if u!=up[a]: THIN[u].append(a)
class Obj(Ob):
    def __init__(s,p):
        super().__init__(p); b=open(p,'rb').read(); _,ns,_,ps,nn,_,_=struct.unpack_from('<HHIIIHH',b,0); s.sel={}; s.weak={}; i=0
        while i<nn:
            q=ps+18*i; v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,q+8)
            if c==3 and ax and v==0 and sc>0 and sc not in s.sel: s.sel[sc]=b[q+32]
            if c==105 and ax: s.weak[i]=struct.unpack_from('<I',b,q+18)[0]
            i+=1+ax
    def kind(s,f): sc,v,c=s.fn[f]; return 'static' if c==3 else 'strong' if s.sel.get(sc,0) in(0,1) else 'pick-any'
    def target(s,i):
        if i in s.weak: i=s.weak[i]
        n,v,sc,c=s.sy[i]; k=ah(n)
        if sc<=0 and k in s.fn: return s.fn[k][0],k
        return sc,k
    def ext(s,i):      # a reference that the linker resolves by name: no static symbol
        if i in s.weak: return True
        return s.sy[i][3]==2
    def reach(s,roots):
        seen={}; q=[]
        for f in roots:
            a=s.fn[f][0]
            if a not in seen: seen[a]=None; q.append(a)
        names=set()
        while q:
            k=q.pop(0)
            for o,i,t in s.sec[k][2]:
                sc,n=s.target(i); (names.add(n) if s.ext(i) else None)
                if sc>0 and sc!=k and not s.sec[sc][0].startswith('.debug') and sc not in seen: seen[sc]=k; q.append(sc)
        return seen,names
def homes(n): 
    H=T.get(n)
    if not H and n[:4] in('??_G','??_E'): H=T.get(('??_E' if n[2:4]=='_G' else '??_G')+n[4:])
    return sorted(H or ())
def form(o,n):
    d,R,_,_=o.code(n); return hashlib.md5(d+repr([(p,min(T[ah(y[0])]) if T.get(ah(y[0])) else re.sub(r'\$T?\d+','$',y[0]),t) for p,y,t in R]).encode()).hexdigest()[:8]
if __name__=='__main__':
    L=open(A[1]).read().split() if len(A)>1 else sorted(UN); D=collections.defaultdict(list); REF=collections.Counter(); cn=collections.Counter(); out=['\t'.join('home unit kind state used chain size form homes_of_the_name function text'.split())]; rows=0; AL=collections.defaultdict(collections.Counter)
    for u in L:
        p=UN[u]
        if not os.path.exists(p): cn['NO OBJECT']+=1; out.append('\t'.join((u,u,'','no object','','','','','','',''))); continue
        o=Obj(p); cn['objects']+=1; roots=[]; own={}; cn['objects without a function']+=not o.fn
        for a in [u]+THIN[u]:
            f=LEAF.get(a)
            if f not in o.fn: f=next((x for x in sorted(BY.get(a,())) if x in o.fn),None) or next((x for x,(k,v,c) in o.fn.items() if c==2 and a not in homes(x) and not homes(x) and len(o.code(x)[0])>=5 and compare(o,x,a)[0]!='differs'),None)
            if not f: f=next((x for x in o.fn if a in homes(x)),None) or next((x for x in o.fn if x not in own and not homes(x) and compare(o,x,a)[0]=='equal' and len(o.code(x)[0])>=5),None)      # thunks and the like: the name has the address or the code is that of the address
            if f: roots.append(f); own.setdefault(f,a); rows+=1
            else: cn['row without its function in the object']+=1; out.append('\t'.join((a,u,'','own function not found','','','','','',LEAF.get(a,'-'),'')))
        s,names=o.reach(roots); ex=[f for f in o.fn if f not in roots and o.kind(f)=='strong']; s2,n2=o.reach(roots+ex); REF.update(names)
        for n,(k,v,c) in o.fn.items():
            H=homes(n); kd=o.kind(n); cn['functions']+=1
            if n in own and own[n] not in H: H=sorted(H+[own[n]])
            if not H:
                cn['without an address',kd]+=1
                if kd!='static': D[n].append((u,kd,'-','',form(o,n)))
                continue
            R=[(h,)+compare(o,n,h) for h in H]; e=next((x for x in R if x[1]=='equal'),None) or next((x for x in R if x[1]=='unknown'),None) or R[0]; r='own' if n in own else 'used' if k in s else 'by another strong function' if k in s2 else 'no'
            cn['with an address',kd,e[1],r]+=1; fo=form(o,n) if e[1]!='equal' else ''
            if e[1]=='equal' and e[2].startswith('equal under') and r!='no':      # a name without an address at the place where Fable.exe calls z, with z's code
                for x in e[2].split(': ',1)[1].split(' ; '):
                    q,z=x.rsplit(' = ',1); g=[y for y in o.fn if y.startswith(ah(q)[:60]) and not T.get(y) and o.kind(y)!='static']
                    for y in g:
                        if len(g)==1 or compare(o,y,z)[0]=='equal': AL[y][z]+=1
            if kd!='static': D[n].append((u,kd,e[1],e[0],fo))
            if len(H)>1: cn['name with two or more addresses',e[1]]+=1
            if e[1]!='equal' or (n in own and e[0]!=own[n] and next(x for x in R if x[0]==own[n])[1]!='equal'):
                ch=''
                if k in s2:
                    j=k; c=[]
                    while j is not None: c.append(o.name(j)[:60]); j=s2[j]
                    ch=' <- '.join(c[1:])
                out.append('\t'.join((e[0],u,kd,e[1],r,ch,str(len(o.code(n)[0])),fo,' '.join(H),n,e[2].replace('\t',' ')[:900])))
    G=['\t'.join('function address_from_the_call_places objects_that_refer_to_it definers forms first_object its_state equal_definers text'.split())]; od={x.strip():i for i,x in enumerate(open(os.environ.get('ORDER',W+'rebuild/oracles/link_order.txt')))}
    for n in sorted(x for x in D if REF.get(x) and all(y[2]=='-' for y in D[x])):
        X=sorted(D[n],key=lambda x:od.get(x[0],10**9)); Z=sorted(AL.get(n,())); fm=len({x[4] for x in X}); cn['name without an address, code refers to it','address known from the call places' if Z else 'address not known','one form' if fm==1 else 'several forms']+=1
        st=[]
        for x in X if Z else (): o=Obj(UN[x[0]]); st.append(next((c for c in (compare(o,n,z) for z in Z) if c[0]=='equal'),None) or compare(o,n,Z[0]))
        G.append('\t'.join(map(str,(n,' '.join(Z) or '-',REF[n],len(X),fm,X[0][0],st[0][0] if st else '-',sum(x[0]=='equal' for x in st),st[0][1][:400] if st else ''))))
    open(A[0]+'.noaddr.tsv','w',encoding='latin1').write('\n'.join(G)+'\n')
    open(A[0]+'.copies.tsv','w',encoding='latin1',errors='replace').write('\n'.join(out)+'\n'); pickle.dump((dict(D),REF,cn,rows),open(A[0]+'.def.pkl','wb'))
    with open(A[0]+'.num.txt','w') as f:
        print('rows with their function',rows,'%.0f s'%(time.time()-t0),file=f); [print(n,*(k if isinstance(k,tuple) else [k]),sep='\t',file=f) for k,n in cn.most_common()]
