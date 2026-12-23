#!/usr/bin/env python3
"""prove.py ROW...: applies every scripted edit of the row (tmp/plan.tsv order), compiles the landed and the new text in C4's folder, and checks
 1 every section and relocation is the same under one map old name -> new name; 2 the row's own function equals retail; 3 each name of the row's own function
   that changed is now the name that stands at retail's target, none got worse.  Verdict per row in tmp/prove.tsv."""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
from coffu import *
import respell as RS, plan as PL
ent=CP.catalog(W); X_=Exe()
def final():
    d={r['address']:r['symbol'] for r in tsv(W+'/rebuild/oracles/self_symbols.tsv') if r['symbol']}
    for r in tsv(T+'/tmp/decide.tsv'): d[r['home']]=r['N']
    return d
def objmap(a,b):
    """({old: new}, '') when the two objects agree but for names"""
    F,s=coff(a); G,q=coff(b); M={}
    k=lambda F: [i for i in F if not F[i]['name'].startswith(('.debug','.drectve'))]
    A,B=k(F),k(G)
    if len(A)!=len(B): return M,'%d sections against %d'%(len(A),len(B))
    def pair(o,n,w):
        if o.startswith('$') and n.startswith('$'): return ''
        if M.setdefault(o,n)!=n: return 'name %s stands for %s and %s'%(o[:60],M[o][:60],n[:60])
        return ''
    for i,j in zip(A,B):
        f,g=F[i],G[j]
        if f['name']!=g['name'] or len(f['data'])!=len(g['data']) or len(f['rel'])!=len(g['rel']): 
            nm=[y['name'] for y in s.values() if y['sec']==i and y['cls']==2]; return M,'section %s of %s: size %d against %d'%(f['name'],(nm or ['?'])[0][:70],len(f['data']),len(g['data']))
        if f['data']!=g['data']: 
            nm=[y['name'] for y in s.values() if y['sec']==i and y['cls']==2]; return M,'bytes of %s differ'%(nm or ['?'])[0][:80]
        if f['sel']!=g['sel']: return M,'selection'
        for (o,x,t),(o2,x2,t2) in zip(f['rel'],g['rel']):
            if (o,t)!=(o2,t2): return M,'relocation'
            e=pair(s[x]['name'],q[x2]['name'],0)
            if e: return M,e
        da=[y for y in s.values() if y['sec']==i and y['cls']==2]; db=[y for y in q.values() if y['sec']==j and y['cls']==2]
        if len(da)!=len(db): return M,'symbols of a section'
        for y,z in zip(da,db):
            e=pair(y['name'],z['name'],0)
            if e: return M,e
    return M,''
PUSE=None
def puse():
    """landed callers per bound name"""
    global PUSE
    if PUSE is None:
        PUSE=C.defaultdict(set)
        for r in tsv(W+'/rebuild/oracles/reloc_bindings.tsv'): PUSE[r['symbol']].add(r['address'])
        PUSE['']= {}
    return PUSE
SELF=None
def selves():
    global SELF
    if SELF is None:
        SELF=C.defaultdict(set)
        for r in tsv(W+'/rebuild/oracles/self_symbols.tsv'): SELF[r['symbol']].add(r['address'])
    return SELF
def build(a,plan,t0):
    """(text, done, missed) of the edits of plan"""
    t=t0; done=[]; miss=[]; mv=[]
    for r in plan:
        RS.reset(); RS.MOVES+=mv
        try:
            t,ops=RS.edit_base(t,r['X'],r['N'],PL.D,PL.isns) if r.get('mode')=='base' else RS.edit(t,r['X'],r['N'],r['side']=='self',PL.D,PL.isns)
            done.append(r); mv=list(RS.MOVES)
        except Exception as e: miss.append((r,str(e)))
    if done:
        try: t=RS.tidy(t0,t)
        except RS.Hand as e: miss+=[(r,str(e)) for r in done]; done=[]
    return t,done,miss
def okown(r):
    """an own name may change along only when class and function word stay and it is not one of the per-address stand-in lists"""
    if not r.get('own'): return True
    w,s1=r['own'].split(' -> '); 
    if '$_List_base' in s1 or 'list_T' in w: return False
    k=lambda s:(lambda q:(q['fn'],re.sub(r'(_00\w{6}|_Methods|Methods|_Retail)$','',q['cls'] or '')))(DC.parse(s) or dict(fn=s,cls=''))
    a,b=k(w),k(s1)
    if a!=b: return a[0]==b[0] and s1.count('?$')>w.count('?$') and '_List' not in s1
    ty=lambda s:[re.sub(r'.*::','',z) for z in re.findall(r'(?:class|struct) ((?:\w+::)*\w+)',DC.demangle([s]).get(s,''))]
    x,y=ty(w),ty(s1)
    return all(z in y or re.match(r'S[A-Z]\w*\d|SCompare|CResult',z) for z in x)
def good(r): return r['verdict'].startswith('PROVEN') and okown(r)
def prove(a,plan,keep=True):
    """all edits together; when that fails, one at a time: the plain edit, else the base-class form; keeps those that pass"""
    plan=[dict(e) for e in plan]; r=prove1(a,plan)
    if good(r) and r['verdict']=='PROVEN': return r
    ok=[]; bad=[]; best=None
    for e in plan:
        q=prove1(a,ok+[e])
        if not (good(q) and q['verdict']=='PROVEN') and e['side']!='self':
            f=dict(e,mode='base'); q2=prove1(a,ok+[f])
            if good(q2) and q2['verdict']=='PROVEN': q,e=q2,f
        if good(q) and q['verdict']=='PROVEN': ok.append(e); best=q
        else:
            if q['verdict']=='PROVEN': q=dict(q,verdict='own name would change',note=q['own'])
            bad.append((e,q))
    if not ok: r=dict(r) if not r['verdict'].startswith('PROVEN') else dict(row=a,verdict='own name would change',note=r.get('own','')); r['bad']=[(e['i'],q['verdict'],q.get('note','')[:200]) for e,q in bad]; return r
    best=prove1(a,ok); best['base']=[e['i'] for e in ok if e.get('mode')]
    if bad: best['verdict']='PROVEN in part'
    best['bad']=[(e['i'],q['verdict'],q.get('note','')[:200]) for e,q in bad]; return best
def flip(t,got,N):
    """a class / struct key deep in a template argument: found by the letter that differs between the two decorated names"""
    if len(got)!=len(N): return None
    D=[i for i,(x,y) in enumerate(zip(got,N)) if x!=y]
    if not D or any({got[i],N[i]}!={'U','V'} for i in D): return None
    for i in D:
        m=re.match(r'[UV](?:\?\$)?(\w+)@',N[i:])
        if not m: return None
        k='class' if N[i]=='V' else 'struct'; t2=RS.setkey(t,m[1],k,[])
        o='struct' if k=='class' else 'class'; t2=re.sub(r'\b%s ((?:\w+::)*%s\b)'%(o,m[1]),lambda z:k+' '+z[1],t2)
        if t2==t: return None
        t=t2
    return t
def prove1(a,plan):
    t0=PL.text(ent,a); t,done,miss=build(a,plan,t0)
    if not done: return dict(row=a,verdict='no edit',note='; '.join(m for _,m in miss)[:200])
    r=check(a,t,done,plan)
    if r['verdict']=='name not reached' and r.get('pairs'):
        t2=t
        for got,N in r['pairs']: t2=flip(t2,got,N) if t2 else None
        if t2:
            q=check(a,t2,done,plan)
            if q['verdict'].startswith('PROVEN'): q['note']+=' (class/struct key set)'; r=q
    if r['verdict']=='PROVEN' and miss: r['verdict']='PROVEN in part'; r['bad']=[(e['i'],'hand',m) for e,m in miss]
    return r
def check(a,t,done,plan,fin=None,exe=None,where=None):
    dn=where or T+'/tmp/new'; os.makedirs(dn,exist_ok=True); bn=os.path.basename(src(ent,a)); p=dn+'/'+bn; open(p,'w',encoding='latin1').write(t)
    fl=flags_of(ent[a]); ts=ent[a].get('Compiler',''); o0,o1=T+'/tmp/obj/%s.obj'%a,dn+'/%s.obj'%a
    if not os.path.exists(o0):
        ok,m=cc(src(ent,a),o0,fl,toolset=ts)
        if not ok: return dict(row=a,verdict='HEAD does not compile',note=m[:200])
    if os.path.exists(o1): os.remove(o1)
    ok,m=cc(p,o1,fl,toolset=ts)
    if not ok: return dict(row=a,verdict='compile',note=' '.join(l for l in m.splitlines() if 'error' in l)[:300].replace('\t',' '))
    M,e=objmap(o0,o1)
    if e: return dict(row=a,verdict='object',note=e)
    f0=funcs(o0); fin=fin or final(); va=int(a,16); me=[]; HM=C.defaultdict(set); seen={}
    for z in tsv(T+'/tmp/decide.tsv'): HM[z['N']].add(z['home'])
    for n,f in f0.items():
        d,tg=vs_retail(f,va,X_)
        if not d: me.append((n,tg))
    if not me: return dict(row=a,verdict='own function not found equal to retail',note='')
    n,tg=max(me,key=lambda z:len(f0[z[0]][0])); good=[];worse=[];left=[];own=''
    for s_,ts_ in list(tg.items())+[(n,{va})]:
        h='%08x'%min(ts_); w=fin.get(h); s1=M.get(s_,s_); seen.setdefault(s1,[]).append((h,w))
        if w is None:
            if s1!=s_: left.append('%s now %s at %s (no landed name to compare)'%(s_[:50],s1[:50],h))
            continue
        if s_!=w and s1==w: good.append(h)
        elif s_==w and s1!=w:
            u=puse().get(w,set())-{a}; o=selves().get(s1,set())-{a}
            if s_==n and not PL_pdb().get(w) and not u and not o and DC.standing(s1,PL_pdb())>=DC.standing(w,PL_pdb()) and DC.standing(w,PL_pdb())<=1: own='%s -> %s'%(w,s1)
            else: worse.append('%s now %s at %s%s%s'%(s_[:60],s1[:60],h,' used by '+','.join(sorted(u)[:4]) if u and s_==n else '',' name held by '+','.join(o) if o else ''))
        elif s1!=w: left.append(h)
    un=[r['X'] for r in done if r['X'] not in M]
    if un: return dict(row=a,verdict='name not used',note='the landed object has no %s'%un[0][:150])
    al=[(M.get(r['X'],r['X']),r['N']) for r in done if M.get(r['X'],'')!=r['N']]
    wr=[(N,z) for N in {z['N'] for z in done} for z in seen.get(N,[]) if z[1]!=N]      # a handed-back name that is not the one that stands at retail's target
    un=sorted({z['N'] for z in done}-set(seen))      # names the row's own function does not call: only the object map speaks for them
    if wr: return dict(row=a,verdict='wrong target',note='%s bound to %s, where %s stands'%(wr[0][0][:80],wr[0][1][0],str(wr[0][1][1])[:80]))
    v='worse' if worse else 'name not reached' if al else 'PROVEN'
    r=dict(row=a,verdict=v,note='closed %s%s%s%s'%(','.join(good) or '-',(' WORSE '+'; '.join(worse)) if worse else '',(' not reached '+'; '.join('%s got %s'%(N[:70],g[:70]) for g,N in al)) if al else '',' left '+'; '.join(left)[:200] if left else ''),done=[z['i'] for z in done],of=len(plan),unseen=un)
    if own: r['own']=own
    if v=='name not reached' and not worse: r['pairs']=al
    if v=='PROVEN': r['text']=t; r['names']={x:y for x,y in M.items() if x!=y}
    return r
import decide as DC
def PL_pdb():
    global _P
    try: return _P
    except NameError: _P=DC.NS.pdb_sets(); return _P
def rows():
    P=C.defaultdict(list)
    for r in tsv(T+'/tmp/plan.tsv'):
        if r['state']=='auto' or 'noauto' in r: P[r['row']].append(r)
    return P
if __name__=='__main__':
    P=rows()
    for a in sys.argv[1:]:
        r=prove(a,P[a]); print(a,r['verdict'],'|',r.get('note','')[:330],'|',r.get('done'),'of',r.get('of')); sys.stdout.flush()
        open(T+'/tmp/prove.tsv','a').write('\t'.join([a,r['verdict'],r.get('note','')])+'\n')
