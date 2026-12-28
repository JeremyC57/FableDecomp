import pickle,os,re,collections,sys
S=os.environ['S'];W=S+'/wt_coord';sys.path.insert(0,W+'/tools/decomp_pipeline')
import naming_status as NS
R=pickle.load(open(S+'/tmp1/na/rows.pkl','rb'))
AN=re.compile(r'\?A0x[0-9a-f]{8}')
def N(s): s=AN.sub('?A0x',s); return '??_G'+s[4:] if s.startswith('??_E') else s
self_={a:N(r['self']) for a,r in R.items() if r['self']}
tb=set()
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    x=l.split('\t')
    if len(x)>1: tb.add((N(x[0]),x[1]))
P=collections.defaultdict(lambda: collections.defaultdict(set)) # target -> sym -> callers
stale=collections.Counter();pairs=set()
for a,r in R.items():
    for s,t in r['refs']:
        t=t.lower();P[t][N(s)].add(a);pairs.add((N(s),t))
nb=[p for p in pairs if p not in tb]
print('distinct (name,address) pairs',len(pairs),'not in binding table',len(nb),'table lines nobody uses',len(tb-pairs))
print(nb[:6])
pickle.dump((dict((t,{k:v for k,v in d.items()}) for t,d in P.items()),self_),open(S+'/tmp1/na/P.pkl','wb'))
# A: code target that is a landed row
rt=[t for t in P if t in R]; bad=[];pairsbad=0;sites=0;rows=set()
for t in rt:
    if t not in self_: continue
    w={s:c for s,c in P[t].items() if s!=self_[t]}
    if w: bad.append(t);pairsbad+=len(w);sites+=sum(len(c) for c in w.values());[rows.update(c) for c in w.values()]
print('A landed functions referenced',len(rt),'with a differing name at some user',len(bad),'names',pairsbad,'row uses',sites,'rows',len(rows))
sec=lambda t:'text' if int(t,16)<0x0121c000 else 'data'
nr=[t for t in P if t not in R]
m=[t for t in nr if len(P[t])>1]
print('B targets without a row',len(nr),collections.Counter(map(sec,nr)),'several names',len(m),collections.Counter(map(sec,m)))
# C one name several addresses
Q=collections.defaultdict(set)
for t,d in P.items():
    for s in d: Q[s].add(t)
SS=collections.defaultdict(set)
for a,s in self_.items(): SS[s].add(a);
c1={s:v for s,v in SS.items() if len(v)>1}
c2={s:v|SS.get(s,set()) for s,v in Q.items() if len(v|SS.get(s,set()))>1}
print('C one name on several landed rows',len(c1),'rows',sum(map(len,c1.values())),'| one name used for several addresses',len(c2),'addresses',sum(map(len,c2.values())))
# ---- classification of A
pdb=NS.pdb_names()
def desc(f):
    d={}
    for l in open(W+'/rebuild/oracles/'+f).read().splitlines()[1:]:
        x=l.split('\t'); d[(x[0].lower().replace('0x','').zfill(8),N(x[1]))]=x[2]
    return d
DE=desc('descriptive_names.tsv');PG=desc('placement_guesses.tsv')
def ev(s,a):
    if NS.STANDIN.search(s) or NS.address_standin(s,a): return 'gen' if DE.get((a,s),'').startswith('generated') else 'standin'
    if s in pdb: return 'pdb'
    if s==N(NS.lib_symbol_at(a) or '-') or not s.startswith('?') and NS.is_std(s): return 'lib'
    if (a,s) in PG: return 'pdb-placed'
    if (a,s) in DE: return 'desc'
    if NS.is_std(s): return 'std'
    return 'unproven'
def head(s): return s.split('@@')[0]
def meth(s):
    m=re.match(r'^\?\?\$?([^@]*)@',s) if s.startswith('??') and not s.startswith('??$') else re.match(r'^\??\??\$?([^@]*)@',s)
    return s[:4] if s.startswith('??_') else s[:3] if s.startswith('??') and not s.startswith('??$') else (m.group(1) if m else s)
K=collections.Counter();KR=collections.defaultdict(set);ex=collections.defaultdict(list);KA=collections.defaultdict(set)
out=open(S+'/tmp1/na/CALLS.tsv','w');out.write('address\thome_name\thome_evidence\tused_name\tused_evidence\tkind\trows\n')
for t in sorted(bad):
    h=self_[t]
    for s,c in sorted(P[t].items()):
        if s==h: continue
        k='access' if NS.access_only(s,h) else 'types' if head(s)==head(h) else 'class' if meth(s)==meth(h) else 'other'
        e=(ev(h,t),ev(s,t));K[(k,)+e]+=1;KR[k]|=c;KA[k].add(t);ex[(k,)+e].append((t,h[:110],s[:110]));out.write('\t'.join([t,h,e[0],s,e[1],k,','.join(sorted(c))])+'\n')
print({k:(sum(v for q,v in K.items() if q[0]==k),'rows',len(KR[k]),'addr',len(KA[k])) for k in KR})
tot=collections.Counter()
for k,v in K.most_common(): tot[k[1:]]+=v
for k,v in tot.most_common(): print(v,'home',k[0],'used',k[1])
import random;random.seed(1)
for q in ['access','types','class','other']:
    l=[x for k,v in ex.items() if k[0]==q for x in [(k[1:],)+y for y in v]]
    for x in random.sample(l,6): print(q,*x,sep=' | ')
# ---- self names
SE=collections.Counter(ev(s,a) for a,s in self_.items());print('self evidence',SE,'no self',len(R)-len(self_))
# ---- one name, one address over everything
al=set(P)|set(self_);one=0;G=collections.Counter()
for t in al:
    ns=set(P.get(t,{}))|({self_[t]} if t in self_ else set())
    G['one' if len(ns)==1 else 'several']+=1
    if len(ns)==1: G['one/'+ev(next(iter(ns)),t)]+=1
print('all addresses',len(al),dict(G))
