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
    import glob
    for f in sorted(glob.glob(os.environ['L']+'/r/pairs_*.pkl'),key=os.path.getmtime)[:-3]: os.remove(f)   # main, 2026-12-27: one cache per head, only the newest three stay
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
# a row changed after the census was read above from an older text (C_JACKRUSH_1 / C_IPTR_1, 2026-12-25: cured rows were named as open callers): judge it by its present text
import glob,hashlib,subprocess
_F={}
def _file(a):
    if a not in _F:
        g=glob.glob('%s/rebuild/src/compiled/%s/%s/*%s.cpp'%(T,a[:2],a[2:4],a)); s=open(g[0],'rb').read() if g else b''
        c='%s/%s.%s.tsv'%(os.environ['CENSUS_CACHE'],a,hashlib.sha1(s).hexdigest()); r=None
        if os.path.exists(c): r=CP._read(os.environ['CENSUS_CACHE'],a,hashlib.sha1(s).hexdigest())
        _F[a]=(s.decode('latin-1'),r)
    return _F[a]
def still(a,nm,t):
    s,r=_file(a)
    if r: return any(N(q[0])==nm and q[1]==t for q in r[0])
    m=re.match(r'\?\?_7(\w+)@',nm)
    if m: return bool(re.search(r'\b(class|struct)\s+%s\b\s*[:{]'%m[1],s))
    k=re.findall(r'[A-Za-z_]\w{3,}',re.sub(r'^\?+[0-9_]?[A-Z0-9]?','',nm)); return not k or k[0] in s or k[0].lstrip('QAEBIMU') in s
for t in sorted(tg):
    want=ren.get(t) or (pr[t][0][2] if t in pr else slf.get(t)); K=set(rows)
    for nm,us in U[t].items():
        if nm==want: continue
        out=sorted(x for x in us-K if still(x,nm,t))
        if out: print('HALF' if nm==slf.get(t) and t in ren else 'OUT',t,nm[:170],'->',want[:170],'|',len(out),*out)
    if t in ren:
        ins=sorted(a for nm,us in U[t].items() if nm!=want for a in us&K if not any(x[0]==a for x in pr[t]))
        if ins: print('IN',t,'kit rows keep the old name',*ins)
