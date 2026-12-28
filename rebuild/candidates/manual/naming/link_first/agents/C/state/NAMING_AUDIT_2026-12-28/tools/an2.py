exec(open('/tmp/claude-0/s/912842151751/scratchpad/tmp1/na/an.py').read().split('import random;')[0].replace('print(','(lambda *a,**k:None)('))
import builtins;pr=builtins.print
# text of every row
txt={}
for a,r in R.items(): txt[a]=open(W+'/rebuild/src/compiled/'+r['cat']['Source'],errors='replace').read()
# Leaf comment vs object
lf=collections.Counter();lb=[]
for a,s in self_.items():
    m=re.search(r'^// Leaf:\s*(\S+)',txt[a],re.M); l=N(m.group(1)) if m else ''
    k='no leaf line' if not m else 'same' if l==s else 'differs' if l.startswith(('?','_','@')) else 'plain/prefix'
    lf[k]+=1
    if k=='differs': lb.append((a,l[:90],s[:90]))
pr('LEAF comment vs object',dict(lf));[pr('  ',x) for x in lb[:5]]
# file name vs function name
def parts(s):
    if not s.startswith('?'): return None
    if s.startswith('??$'): return meth(s),None
    if s.startswith('??_G'): return 'scalar',NS.klass(s)
    if s.startswith('??0'): return 'ctor',NS.klass(s)
    if s.startswith('??1'): return 'dtor',NS.klass(s)
    if s.startswith('??'): return None
    return meth(s),NS.klass(s)
fn=collections.Counter();fx=[]
def norm(x): return re.sub(r'[^a-z0-9]','',x.lower())
for a,s in self_.items():
    p=parts(s)
    if not p: fn['skip']+=1;continue
    f=norm(os.path.basename(R[a]['cat']['Source'])[:-13]); me=norm(p[0]);kl=norm(p[1] or '')
    okm=me in f or p[0] in('ctor','dtor','scalar') and (re.search('ctor|dtor|construct|destr|delet|scalar|vecdel',f) is not None or kl and f.count(kl)>1)
    okk=not kl or kl in f
    k='ok' if okm and okk else 'class differs' if okm else 'function differs' if okk else 'both differ'
    fn[k]+=1
    if k!='ok': fx.append((k,ev(s,a),a,os.path.basename(R[a]['cat']['Source'])[:-4],s[:80]))
pr('FILE name vs function',dict(fn),'with pdb name:',collections.Counter(x[0] for x in fx if x[1] in('pdb','pdb-placed')))
import random;random.seed(3);[pr('  ',*x) for x in random.sample(fx,12)]
# self names with pdb evidence of same Class::method but other signature
ph=collections.defaultdict(set)
for s in pdb: ph[head(s)].add(s)
U=[(a,s) for a,s in self_.items() if ev(s,a)=='unproven'];c=collections.Counter()
for a,s in U:
    v=ph.get(head(s))
    c['same Class::name in PDB, other types' if v and s.startswith('?') else 'C name' if not s.startswith('?') else 'function name nowhere in the PDBs']+=1
pr('unproven self names',len(U),dict(c));[pr('  ',a,s[:120]) for a,s in random.sample(U,14)]
S2=[(a,s) for a,s in self_.items() if ev(s,a)=='standin'];c=collections.Counter()
rt=set(P)
pr('standin self',len(S2),'used by other landed code',sum(any(b!=a for d in P.get(a,{}).values() for b in d) for a,s in S2));[pr('  ',a,s[:120]) for a,s in random.sample(S2,14)]
pr('shared self names');[pr('  ',len(v),s[:110],sorted(v)[:3],ev(s,sorted(v)[0])) for s,v in sorted(c1.items(),key=lambda x:-len(x[1]))[:22]]
pr('name for several addresses');[pr('  ',len(v),s[:110],sorted(v)[:4]) for s,v in sorted(c2.items(),key=lambda x:-len(x[1])) if s not in c1][:0]
c3={s:v for s,v in c2.items() if s not in c1};pr('not among shared self:',len(c3));[pr('  ',s[:120],sorted(v)[:4]) for s,v in list(c3.items())[:12]]
DT=[(t,s) for t,d in P.items() if t not in R for s in d];pr('DATA names',collections.Counter(ev(s,t) for t,s in DT));
mm=[t for t in P if t not in R and len(P[t])>1];pr('data several names rows',len({x for t in mm for c in P[t].values() for x in c}));[pr('  ',t,[(s[:60],len(c)) for s,c in P[t].items()][:4]) for t in random.sample(mm,8)]
pickle.dump(txt,open(S+'/tmp1/na/txt.pkl','wb'))
