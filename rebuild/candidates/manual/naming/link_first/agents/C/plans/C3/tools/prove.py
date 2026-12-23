#!/usr/bin/env python3
"""prove.py ROW...: applies every scripted edit of the row (tmp/plan.tsv order), compiles the landed and the new text in C4's folder, and checks
 1 every section and relocation is the same under one map old name -> new name; 2 the row's own function equals retail; 3 each name of the row's own function
   that changed is now the name that stands at retail's target, none got worse.  Verdict per row in tmp/prove.tsv."""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C3/tools/c4')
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
    sdd=lambda F,s,L: {i:y['name'] for i in L for y in s.values() if y['sec']==i and y['cls']==2 and y['name'].startswith('??_G') and F[i]['sel']}
    ga,gb=sdd(F,s,A),sdd(G,q,B)   # C3: a stand-in's own unreferenced deleting destructor copy may go (or come) with the stand-in class
    if len(ga)!=len(gb):
        A=[i for i in A if i not in ga]; B=[i for i in B if i not in gb]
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
def prove(a,plan,keep=True):
    t0=PL.text(ent,a); t=t0; done=[]; miss=[]
    for r in plan:
        X,N=r['X'],r['N']
        try: t,ops=RS.edit(t,X,N,r['side']=='self',PL.D,PL.isns); done.append(r)
        except Exception as e: miss.append((r,str(e)))
    if not done: return dict(row=a,verdict='no edit',note='; '.join(m for _,m in miss)[:200])
    os.makedirs(T+'/tmp/new',exist_ok=True); bn=os.path.basename(src(ent,a)); p=T+'/tmp/new/'+bn; open(p,'w',encoding='latin1').write(t)
    fl=flags_of(ent[a]); ts=ent[a].get('Compiler',''); o0,o1=T+'/tmp/obj/%s.obj'%a,T+'/tmp/new/%s.obj'%a
    if not os.path.exists(o0):
        ok,m=cc(src(ent,a),o0,fl,toolset=ts)
        if not ok: return dict(row=a,verdict='HEAD does not compile',note=m[:200])
    ok,m=cc(p,o1,fl,toolset=ts)
    if not ok: return dict(row=a,verdict='compile',note=' '.join(l for l in m.splitlines() if 'error' in l)[:300].replace('\t',' '))
    M,e=objmap(o0,o1)
    if e: return dict(row=a,verdict='object',note=e)
    f0,f1=funcs(o0),funcs(o1); fin=final(); va=int(a,16); me=[]
    for n,f in f0.items():
        d,tg=vs_retail(f,va,X_)
        if not d: me.append((n,tg))
    if not me: return dict(row=a,verdict='own function not found equal to retail',note='')
    n,tg=max(me,key=lambda z:len(f0[z[0]][0])); good=[];worse=[];left=[]
    for s_,ts_ in list(tg.items())+[(n,{va})]:
        h='%08x'%min(ts_); w=fin.get(h); s1=M.get(s_,s_)
        if w is None: 
            if s1!=s_: left.append('%s now %s at %s (no landed name to compare)'%(s_[:50],s1[:50],h))
            continue
        if s_!=w and s1==w: good.append(h)
        elif s_==w and s1!=w: worse.append('%s now %s at %s'%(s_[:60],s1[:60],h))
        elif s1!=w: left.append(h)
    al=[r for r in done if M.get(r['X'] if r['side']!='self' else r['X'],'')!=r['N']]
    v='PROVEN' if not worse and not al else 'worse' if worse else 'name not reached'
    if v=='PROVEN' and miss: v='PROVEN in part'
    return dict(row=a,verdict=v,note='closed %s%s%s%s'%(','.join(good) or '-',(' WORSE '+'; '.join(worse)) if worse else '',(' not reached '+'; '.join('%s got %s'%(r['N'][:70],M.get(r['X'],'?')[:70]) for r in al)) if al else '',' left '+'; '.join(left)[:200] if left else ''),done=len(done),of=len(plan))
def rows():
    P=C.defaultdict(list)
    for r in tsv(T+'/tmp/plan.tsv'):
        if r['state']=='auto': P[r['row']].append(r)
    return P
if __name__=='__main__':
    P=rows()
    for a in sys.argv[1:]:
        r=prove(a,P[a]); print(a,r['verdict'],'|',r.get('note','')[:330],'|',r.get('done'),'of',r.get('of')); sys.stdout.flush()
        open(T+'/tmp/prove.tsv','a').write('\t'.join([a,r['verdict'],r.get('note','')])+'\n')
