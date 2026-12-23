#!/usr/bin/env python3
"""work.py ROW.. | next N: per row: compile the landed text (tmp/obj), read which spellings of tmp/edits.tsv its object really has, apply the scripted edits
(realcall.py for destructors of the string / base classes, else C4's respell.py), compile the new text (tmp/new), compare.
PROVEN = every section and relocation is the same under one map old name -> new name, the row's own function equals retail, every spelling got its name, and no name
of the own function is worse than before at retail's call target.  Result lines: tmp/work.tsv (row, verdict, entries done, note); per spelling: tmp/uses.tsv."""
import sys,os,re,time,json,collections
sys.dont_write_bytecode=True; sys.path.append(os.environ['FABLE_ROOT']+'/tools/decomp_pipeline'); H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H+'/c4',H]
from data import *
from coffu import *
import respell as RS, plan as PL, prove as PR, ov, realcall as RC
import ext, naming_status as NS
PDBN=NS.pdb_sets()
ent=ov.ent; X_=Exe()
RD=lambda p:[l.rstrip('\n').split('\t') for l in open(T+'/tmp/'+p)]
def final():
    d={r['address']:r['symbol'] for r in tsv(W+'/rebuild/oracles/self_symbols.tsv') if r['symbol']}
    F=json.load(open(T+'/tmp/facts3.json')); d.update({e['t']:e['P'] for e in F}); d.update({r[2]:r[5] for r in RD('decide.tsv')[1:]}); return d
FIN=final(); HOV=T+"/tmp/hov"
def text(a): return open(src(ent,a),encoding='latin1',newline='').read().replace('\r\n','\n')
def head(a):
    o=T+'/tmp/obj/%s.obj'%a
    if not os.path.exists(o):
        ok,m=cc(src(ent,a),o,flags_of(ent[a]),toolset=ent[a].get('Compiler',''))
        if not ok: return None,m
    return o,''
ADR={v:k for k,v in FIN.items()}
def copies(p,q):
    """as objmap when the objects differ only in which pick-any copies they carry: sections paired by order among those both have. (map, error, note on copies that came or went)"""
    F,s=coff(p); G,r=coff(q)
    def L(F,s):
        R=[]
        for i in F:
            if F[i]['name'].startswith(('.debug','.drectve')): continue
            R.append((i,[y['name'] for y in s.values() if y['sec']==i and y['cls']==2]))
        return R
    A,B=L(F,s),L(G,r); na={n for _,l in A for n in l}; nb={n for _,l in B for n in l}; M={}; note=[]
    def key(X,i): f=X[i]; return (f['name'],len(f['data']),len(f['rel']))
    go=[(i,l) for i,l in A if l and not set(l)&nb and F[i]['sel']]; come=[(j,l) for j,l in B if l and not set(l)&na and G[j]['sel']==2]
    # a renamed copy is paired by content; what is left over came or went
    for i,l in list(go):
        for j,m in come:
            if key(F,i)==key(G,j) and F[i]['data']==G[j]['data'] and not l[0].startswith('??_G') : go.remove((i,l)); come.remove((j,m)); break
    X=[z for z in A if z not in go]; Y=[z for z in B if z not in come]
    if len(X)!=len(Y): return M,'%d sections against %d without the copies'%(len(X),len(Y)),''
    byn={tuple(l):(j,l) for j,l in Y if l}; used=set(); P=[]
    for i,l in X:
        if l and tuple(l) in byn: P.append((i,l,)+byn[tuple(l)]); used.add(byn[tuple(l)][0])
    ra=[z for z in X if not any(z[0]==w[0] for w in P)]; rb=[z for z in Y if z[0] not in used]
    P+=[(a,l,b,m) for (a,l),(b,m) in zip(ra,rb)]
    def put(o,n):
        if o.startswith('$') and n.startswith('$'): return ''
        return '' if M.setdefault(o,n)==n else 'name %s stands for %s and %s'%(o[:50],M[o][:50],n[:50])
    for i,l,j,m in P:
        f,g=F[i],G[j]
        if key(F,i)!=key(G,j) or f['data']!=g['data']: return M,'section of %s: size %d against %d'%((l or ['?'])[0][:80],len(f['data']),len(g['data'])),''
        for (o,x,t),(o2,x2,t2) in zip(f['rel'],g['rel']):
            if (o,t)!=(o2,t2): return M,'relocation',''
            e=put(s[x]['name'],r[x2]['name'])
            if e: return M,e,''
        for y,z in zip(l,m):
            e=put(y,z)
            if e: return M,e,''
    fn=funcs(q)
    for j,m in come:
        if m[0] in fn:
            h=ADR.get(m[0]); d=vs_retail(fn[m[0]],int(h,16),X_)[0] if h else None
            if d: return M,'new copy of %s differs from retail %s'%(m[0][:80],h),''
            note.append('+copy %s%s'%(m[0][:80],' = retail '+h if h else ' (no landed address)'))
        else: note.append('+copy '+m[0][:60])
    for i,l in go: note.append('-copy '+l[0][:80])
    return M,'',' | copies: '+'; '.join(note)
def cls(s):
    m=re.match(r'\?\w+@(\w+)@@',s); return m and m[1] in ext._CL and not re.search(r'_Retail$|_[0-9a-f]{8}',m[1])
def cls2(s,s1):
    a,b=re.match(r'\?\w+@(\w+)@@',s),re.match(r'\?\w+@(\w+)@@',s1); return a and b and a[1]!=b[1] and a[1] in ext._CL and a[1] not in('CRetailVector',)
def compare(a,o0,o1,want):
    """(verdict, note). want: [(X,N)]"""
    M,e=PR.objmap(o0,o1); extra=''
    if e:
        M,e2,extra=copies(o0,o1)
        if e2: return 'object differs',e+' / '+e2
        eq=lambda o: any(not vs_retail(f,int(a,16),X_)[0] for f in funcs(o).values())
        if eq(o0) and not eq(o1): return 'object differs','the own function changed its code'
    f0=funcs(o0); va=int(a,16); me=[(n,vs_retail(f,va,X_)[1]) for n,f in f0.items() if not vs_retail(f,va,X_)[0]]
    if not me: return 'own function not found equal to retail',''
    n,tg=max(me,key=lambda z:len(f0[z[0]][0])); worse=[];good=[];ownc=''
    for s,t in list(tg.items())+[(n,{va})]:
        h='%08x'%min(t); w=FIN.get(h); s1=M.get(s,s)
        if w is None: continue
        if s!=w and s1==w: good.append(h)
        elif s==w and s1!=w and s==n and t=={va} and (s1 in PDBN or s not in PDBN and not cls(s) and not cls2(s,s1)): ownc=s1   # the row's own landed name moves to the PDB spelling with its class
        elif s==w and s1!=w: worse.append('%s now %s at %s'%(s[:60],s1[:60],h))
        elif s1!=w and s in {x for x,_ in want} and s1!=s: worse.append('%s now %s, but %s stands at %s'%(s[:60],s1[:60],w[:60],h))   # an edit that lands on a wrong name
    miss=['%s is %s'%(N[:60],M.get(X,'gone')[:60]) for X,N in want if M.get(X)!=N and not (X not in M and extra)]
    oth=['%s -> %s'%(k,v) for k,v in M.items() if k!=v and k not in [x for x,_ in want]]
    for k,v in M.items():
        if k!=v and k not in [x for x,_ in want] and not k.startswith('$'):
            if k in PDBN and v not in PDBN: worse.append('PDB name %s became %s'%(k[:70],v[:70]))
            ck=re.match(r'\?\w+@(\w+)@@',k); cv_=re.match(r'\?\w+@(\w+)@@',v)
            if ck and cv_ and ck[1]!=cv_[1] and ck[1] in ext._CL and v not in PDBN: worse.append('member of the retail class %s moved to %s'%(ck[1],cv_[1]))
    if worse: return 'worse','; '.join(worse)
    if miss: return 'name not reached','; '.join(miss)
    return 'PROVEN','closed at '+(','.join(good) or '-')+((' | also renamed: '+'; '.join(oth)) if oth else '')+((' | OWN NAME ALSO CHANGES to the PDB spelling '+ownc) if ownc else '')+extra
def run(a,E):
    """E: [(i,dir,X,N)]"""
    o0,m=head(a); U=[]
    if not o0: return 'HEAD does not compile',m[-150:],[(i,d,'?','') for i,d,_,_ in E]
    F,sy=coff(o0); st={}
    for y in sy.values():
        if y['cls']==2: st[y['name']]='defined' if y['sec']>0 or st.get(y['name'])=='defined' else 'external'
    t=t0=text(a); done=[]
    for i,d,x,n in E:
        s=st.get(x)
        if s is None: U.append((i,d,'absent','the object has no such name')); continue
        if d!='self' and s=='defined': U.append((i,d,'own copy','the object defines it (compiler-made or inline pick-any copy)')); continue
        try:
            q=None
            if d=='use' and re.match(r'\?\?1(CCharString|CWideString|CBaseClass)@@',n):
                q,why=RC.edit(t,x,n)
            if q: t=q; op='realcall'
            else: t,ops=RS.edit(t,x,n,d=='self',PL.D,PL.isns); op=' | '.join(ops)
            U.append((i,d,'edited',op)); done.append((x,n))
        except Exception as e: U.append((i,d,'no script',str(e).replace('\n',' ')[:200]))
    if not done: return 'no edit','',U
    os.makedirs(T+'/tmp/new',exist_ok=True); p=T+'/tmp/new/'+os.path.basename(src(ent,a)); open(p,'w',encoding='latin1',newline='').write(t); o1=T+'/tmp/new/%s.obj'%a
    if os.path.exists(o1): os.unlink(o1)
    ok,m=cc(p,o1,flags_of(ent[a]),toolset=ent[a].get('Compiler',''))
    if not ok: return 'compile error',' '.join(l for l in m.splitlines() if 'error' in l)[:300],U
    v,note=compare(a,o0,o1,done); return v,note,U
def edits():
    P=collections.OrderedDict()
    for r in RD('edits.tsv')[1:]: P.setdefault(r[0],[]).append((int(r[1]),r[2],r[3],r[4]))
    return P
if __name__=='__main__':
    P=edits(); fin=set(l[0] for l in RD('work.tsv')) if os.path.exists(T+'/tmp/work.tsv') else set(); t0=time.time()
    if sys.argv[1]=='next': todo=[a for a in P if a not in fin][:int(sys.argv[2])]
    else: todo=sys.argv[1:]
    for a in todo:
        if time.time()-t0>34: break
        try: v,n,U=run(a,P[a])
        except Exception as e: v,n,U='tool error',repr(e),[]
        n=n.replace('\t',' ').replace('\n',' ')
        if sys.argv[1]!='next': print(a,v,'|',n[:300]); [print('    ',*u) for u in U]
        else:
            open(T+'/tmp/work.tsv','a').write('\t'.join([a,v,n])+'\n'); open(T+'/tmp/uses.tsv','a').writelines('\t'.join([a]+[str(z) for z in u])+'\n' for u in U)
    print('left',len([a for a in P if a not in fin])-len(todo) if sys.argv[1]=='next' else '')
