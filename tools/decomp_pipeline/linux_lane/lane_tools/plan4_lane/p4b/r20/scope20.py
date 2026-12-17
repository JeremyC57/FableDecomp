# scope20.py: per CCountedPointer<placeholder> dtor copy: retail TU (bracketing unique agree_pdb FableWin anchors), the TU's
# ~CCountedPointer<T> set from FableWin.pdb / Ego_d carved module streams, Ts already placed at a retail address, placeholders in the run.
import json,collections,re,bisect,sys
S='/tmp/claude-0/s/998039617953/scratchpad'; G=S+'/wt_p4b20/ghidra_out/'
r=json.load(open(S+'/census/out/census/_obj_rec.json'))
def base(o): return o.replace('/','\\').split('\\')[-1].lower()
fwmod=collections.defaultdict(set); dt=collections.defaultdict(dict)   # module -> {T: (src, ord)}
DT=re.compile(r'^\?\?1\?\$CCountedPointer@(.+?)@@@@QAE@XZ$')
for l in open(G+'fablewin_obj_functions.tsv',errors='replace'):
    if l.startswith('#'): continue
    f=l.rstrip('\n').split('\t')
    if len(f)<7: continue
    o=base(f[0])
    if f[6]: fwmod[f[6]].add(o)
    m=DT.match(f[6])
    if m: dt[o][m.group(1)]=('fw',int(f[1]))
def mangle(t):
    t=t.strip()
    c=''
    if t.startswith('const '): c='$$CB'; t=t[6:]
    if t.endswith(' const'): c='$$CB'; t=t[:-6]
    if '<' in t: return None
    parts=t.split('::')
    return c+'V'+'@'.join(reversed(parts))
for l in open(G+'egod_carved_functions.tsv',errors='replace'):
    if l.startswith('#'): continue
    f=l.rstrip('\n').split('\t')
    m=re.match(r'^CCountedPointer<(.+)>::~CCountedPointer<',f[4]) if len(f)>4 else None
    if m:
        t=mangle(m.group(1))
        if t: dt[base(f[0])].setdefault(t,('egod',int(f[1])))
anch={}
for k,e in r.items():
    if e['status']=='agree_pdb' and e['pdb_spelling'] and len(fwmod.get(e['pdb_spelling'],()))==1:
        anch[int(k,16)]=next(iter(fwmod[e['pdb_spelling']]))
ks=sorted(anch)
real={}; ph=[]
for k,e in r.items():
    m=DT.match(e.get('self_leaf') or '')
    if m:
        if 'Unproven' in m.group(1): ph.append(int(k,16))
        else: real[m.group(1)]=int(k,16)
ph.sort()
def tu(x):
    i=bisect.bisect_left(ks,x); lo=ks[i-1] if i>0 else None; hi=ks[i] if i<len(ks) else None
    return (anch.get(lo),anch.get(hi),lo,hi)
groups=collections.defaultdict(list)
for x in ph:
    a,b,lo,hi=tu(x)
    groups[(a if a==b else '?:%s|%s'%(a,b))].append(x)
out=open('scope20.tsv','w'); kinds=collections.Counter()
for o,xs in sorted(groups.items(),key=lambda kv:kv[1][0]):
    if o.startswith('?'):
        for x in xs: out.write('%08x\tgap\t%s\t\t\n'%(x,o)); kinds['gap']+=1
        continue
    cand=dt.get(o,{})
    free=[t for t in cand if t not in real]
    placed=[t for t in cand if t in real]
    n=len(xs); k=('single' if n==1 and len(free)==1 else 'count_eq' if n==len(free) else 'nomod' if not cand else 'count_ne')
    kinds[k]+=n
    for x in xs: out.write('%08x\t%s\t%s\t%d/%d\t%s\n'%(x,k,o,n,len(free),' '.join('%s:%s%d'%(t,cand[t][0],cand[t][1]) for t in free)))
print(kinds, len(ph))
# order check: real copies per module, retail order vs module order
bym=collections.defaultdict(list)
for t,a in real.items():
    for o,c in dt.items():
        if t in c: bym[o].append((a,c[t][1],t,anch.get(a)))
agree=dis=0
for o,l in bym.items():
    if len(l)<2: continue
    l.sort(); ords=[x[1] for x in l]
    ok=ords==sorted(ords) ; agree+=ok; dis+=(not ok)
    if not ok: print('ORDER',o,[(hex(a),i) for a,i,_,_ in l])
print('order agree',agree,'disagree',dis)
# do real copies sit in their module's TU (by bracketing)?
inm=outm=0
for o,l in bym.items():
    for a,i,t,_ in l:
        p,q,_,_=tu(a)
        if p==o or q==o: inm+=1
        else: outm+=1
print('real in own TU',inm,'elsewhere',outm)
# pinning for single / count_eq groups
fwidx=collections.defaultdict(dict)   # module -> decorated -> index
for l in open(G+'fablewin_obj_functions.tsv',errors='replace'):
    if l.startswith('#'): continue
    f=l.rstrip('\n').split('\t')
    if len(f)>=7 and f[6]: fwidx[base(f[0])][f[6]]=int(f[1])
pin=open('pin20.tsv','w')
for o,xs in groups.items():
    if o.startswith('?'): continue
    cand=dt.get(o,{}); free=[t for t in cand if t not in real]
    an_o=sorted((a,fwidx[o].get(r['%08x'%a]['pdb_spelling'])) for a in anch if anch[a]==o)
    an_o=[(a,i) for a,i in an_o if i is not None]
    for x in xs:
        pre=[p for p in an_o if p[0]<x]; post=[p for p in an_o if p[0]>x]
        if not pre or not post: pin.write('%08x\tedge\t%s\t%d/%d\n'%(x,o,len(xs),len(free))); continue
        (la,lo),(ha,hi)=pre[-1],post[0]
        c=[t for t in free if cand[t][0]=='fw' and lo<cand[t][1]<hi]
        same=[y for y in xs if la<y<ha]
        k=('pinned' if len(c)==1 and len(same)==1 else 'gapmulti' if len(same)>1 else 'nocand' if not c else 'multicand')
        k2='eq' if len(xs)==len(free) else 'ne'
        pin.write('%08x\t%s\t%s\t%d/%d\t%s\t%08x:%d-%08x:%d\t%s\n'%(x,k+'_'+k2,o,len(xs),len(free),c[0] if k=='pinned' else '',la,lo,ha,hi,' '.join(c)))
# per-gap census: k placeholders in a gap between consecutive TU anchors vs candidates (free fw Ts with ordinal in the gap)
gp=open('gaps20.tsv','w'); gk=collections.Counter()
for o,xs in groups.items():
    if o.startswith('?'): continue
    cand=dt.get(o,{}); free=[t for t in cand if t not in real]
    an_o=sorted((a,fwidx[o].get(r['%08x'%a]['pdb_spelling'])) for a in anch if anch[a]==o)
    an_o=[(a,i) for a,i in an_o if i is not None]
    gaps=collections.defaultdict(list)
    for x in xs:
        pre=[p for p in an_o if p[0]<x]; post=[p for p in an_o if p[0]>x]
        if not pre or not post: gaps[('edge',)].append(x); continue
        gaps[(pre[-1],post[0])].append(x)
    for g,ys in gaps.items():
        if g==('edge',): gk['edge']+=len(ys); continue
        (la,lo),(ha,hi)=g
        c=sorted([t for t in free if cand[t][0]=='fw' and lo<cand[t][1]<hi],key=lambda t:cand[t][1])
        k='g1' if len(ys)==1 and len(c)==1 else 'geq' if len(ys)==len(c) else 'gne'
        gk[k]+=len(ys)
        gp.write('%s\t%s\t%08x-%08x\t%d-%d\t%d/%d\t%s\t%s\n'%(k,o,la,ha,lo,hi,len(ys),len(c),' '.join('%08x'%y for y in sorted(ys)),' '.join(c)))
print(gk)
