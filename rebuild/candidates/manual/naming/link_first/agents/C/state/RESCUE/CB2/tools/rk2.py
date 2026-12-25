"""rk2.py KITDIR : name agreement of a reader kit. HOME: a callee's new name differs from its home's name after the kit (or home has none). OUT: a row outside the kit still names a renamed home, or a target whose name the kit changes, in the old way (count)."""
import sys,os,pickle,collections
sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP
from collections import defaultdict
KD=sys.argv[1]; T=os.environ['HT']; head=os.popen('git -C %s rev-parse --short=10 HEAD'%T).read().strip(); pk=os.environ['L']+'/r/pairs_%s.pkl'%head
if os.path.exists(pk): P,miss=pickle.load(open(pk,'rb'))
else:
    P,miss=CP.pairs(T,os.environ['CENSUS_CACHE']); ss={q[0]:q[1] for q in (l.rstrip('\n').split('\t') for l in open(T+'/rebuild/oracles/self_symbols.tsv',errors='replace')) if len(q)>1}; idx=CP._index(os.environ['CENSUS_CACHE']); left=[]
    for a in miss:      # rows changed after the census: newest cached text (cmpcopies.py does the same)
        c=sorted(idx.get(a,()),key=lambda h:os.path.getmtime('%s/%s.%s.tsv'%(os.environ['CENSUS_CACHE'],a,h))); r=CP._read(os.environ['CENSUS_CACHE'],a,c[-1]) if c else None
        if r: P[a]=r[0]; P[a+'#self']=ss.get(a,r[1])
        else:
            left.append(a)
            if a in ss: P[a]=[]; P[a+'#self']=ss[a]
    miss=left; pickle.dump((P,miss),open(pk,'wb'))
import re
N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s) if s else s   # one spelling whatever the hash
P={k:(N(v) if k.endswith('#self') else [(N(q[0]),)+tuple(q[1:]) for q in v]) for k,v in P.items()}
rows=open(KD+'/all.txt').read().split(); ren={k:N(v) for k,v in (l.rstrip('\n').split('=',1) for l in open(KD+'/ren.txt'))}
slf={k[:8]:v for k,v in P.items() if k.endswith('#self')}; new=dict(slf); new.update(ren)
U=defaultdict(lambda:defaultdict(set))
for k,v in P.items():
    if k.endswith('#self'): continue
    for q in v: U[q[1]][q[0]].add(k)
pr=defaultdict(list)
for f in ('pairs.tsv','data.tsv'):
    for l in open(KD+'/'+f):
        a,o,n,t=l.rstrip('\n').split('\t')[:4]; pr[t].append((a,N(o),N(n)))
print('rows',len(rows),'renamed',len(ren),'targets',len(pr),'census missing',len(miss))
for t,v in sorted(pr.items()):
    ns={n for _,_,n in v}
    if len(ns)>1: print('TWO',t,ns)
    h=new.get(t)
    if h and h not in ns: print('HOME',t,'home is',h[:200],'| kit calls',list(ns)[0][:200],'| rows',*[a for a,_,_ in v])
tg=set(pr)|set(ren)
for t in sorted(tg):
    want=ren.get(t) or (pr[t][0][2] if t in pr else slf.get(t)); K=set(rows)
    for nm,us in U[t].items():
        if nm==want: continue
        out=sorted(us-K); 
        if out: print('HALF' if nm==slf.get(t) and t in ren else 'OUT',t,nm[:170],'->',want[:170],'|',len(out),*out[:12])
    if t in ren:
        ins=sorted(a for nm,us in U[t].items() if nm!=want for a in us&K if not any(x[0]==a for x in pr[t]))
        if ins: print('IN',t,'kit rows keep the old name',*ins)
