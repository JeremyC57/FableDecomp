# sweep.py OUT : every call and reference of every landed row (census cache: symbol, retail target) against the home of the symbol
import os,re,sys,hashlib,collections,csv
S=os.environ['S']; W=S+'/wt_coord/'; out=sys.argv[1]; os.makedirs(out,exist_ok=True)
N=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
C=collections.defaultdict(dict)
for e in os.scandir(S+'/census/cache'):
    p=e.name.split('.')
    if len(p)==3 and p[2]=='tsv': C[p[0]][p[1]]=e.path
self_=collections.defaultdict(set); home=collections.defaultdict(set)
for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    c=l.rstrip('\n').split('\t')
    if re.fullmatch('[0-9a-f]{8}',c[0]): self_[c[0]].add(N(c[1])); home[N(c[1])].add(c[0])
for l in open(S+'/prog_now/NAMES.tsv',encoding='utf-8'):
    c=l.rstrip('\n').split('\t')
    if re.fullmatch('[0-9a-f]{8}',c[0]) and c[0] not in self_ and c[1]: self_[c[0]].add(N(c[1])); home[N(c[1])].add(c[0])
bind=collections.defaultdict(set)
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='utf-8'):
    c=l.rstrip('\n').split('\t')
    if len(c)>1: bind[N(c[0])].add(c[1].lower())
miss=[]; bad=[]; second=[]; nh=[]; n=0; refs=0; multi=collections.defaultdict(lambda: collections.defaultdict(set)); st=collections.Counter()
for p in (os.path.join(r,f) for r,_,fs in os.walk(W+'rebuild/src/compiled') for f in fs):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',p)
    if not m: continue
    a=m.group(1); n+=1; h=hashlib.sha1(open(p,'rb').read()).hexdigest(); q=C.get(a,{}).get(h)
    if not q: miss.append(a); continue
    L=open(q,encoding='utf-8',errors='replace').read().split('\n'); g=L[0].split('\t'); st[g[1] if len(g)>1 else '?']+=1
    for l in L[1:]:
        c=l.split('\t')
        if len(c)<2: continue
        s,t=N(c[0]),c[1].lower().replace('0x','')
        if not ('00401000'<=t<'0120f000'): continue
        refs+=1; multi[t][s].add(a)
        if s in home and t not in home[s]: bad.append((a,s,t,' '.join(sorted(home[s])[:4]),' '.join(sorted(self_.get(t,[]))[:2])))
        elif s not in home and t in self_: second.append((a,s,t,' '.join(sorted(self_[t])[:2])))
        elif s not in home: nh.append((a,s,t))
def w(f,H,R): open(f'{out}/{f}','w').write('\n'.join('\t'.join(x) for x in [H]+sorted(R))+'\n')
w('BAD.tsv',('row','symbol','retail_target','home_of_symbol','self_at_target'),bad); w('SECOND.tsv',('row','symbol','retail_target','self_at_target'),second); w('NOHOME.tsv',('row','symbol','retail_target'),nh); open(out+'/MISSING.txt','w').write('\n'.join(miss))
mm={t:v for t,v in multi.items() if len(v)>1}
w('TWO_NAMES_IN_USE.tsv',('address','symbol','rows','selfs'),[(t,s,str(len(r))+' '+' '.join(sorted(r)[:5]),' '.join(sorted(self_.get(t,[])))) for t,v in mm.items() for s,r in v.items()])
print('rows',n,'without an entry',len(miss),'grades',dict(st)); print('code references',refs,'to',len(multi),'addresses')
print('name belongs to another address: %d references, %d rows, %d names'%(len(bad),len({x[0] for x in bad}),len({x[1] for x in bad})))
print('second name of a function that has a home: %d references, %d rows, %d addresses'%(len(second),len({x[0] for x in second}),len({x[2] for x in second})))
print('name and target both without a home: %d references, %d addresses'%(len(nh),len({x[2] for x in nh})))
print('addresses called under 2+ names',len(mm))
