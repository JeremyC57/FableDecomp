import csv,os,glob,re,collections
S=os.environ['S'];R=S+'/wt_coord'
ship=set()
for l in open(S+'/log_seen499.txt'):
    m=re.search(r'SHIPPED (\S+).*landed',l)
    if m: ship.add(m[1])
sym={};
for l in open(R+'/rebuild/oracles/self_symbols.tsv'):
    p=l.split('\t'); sym[p[0].lower()]=p[1]
def cls(s):
    s=s or ''
    m=re.match(r'\?\?(?:_[A-Z7]|[0-9])(?:\?\$)?(\w+)@',s) or re.match(r'\?\w+@(\w+)@',s)
    return m[1] if m else ''
tab=collections.defaultdict(set)
for l in open(S+'/research/NODRAFT2.tsv'):
    t,n,f,rows=l.rstrip('\n').split('\t')
    tab[re.sub(r'^\?\?_7(\?\$)?','',n).split('@')[0]].add(t)
last={}
for l in open(R+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>4:
        for a in p[2].replace(' ','').split(','): last[a.lower()]=(p[1],p[4])
K={}
for base in (S+'/codex_review/kits',S+'/lanes/CB1/k',S+'/lanes/CB3/k',S+'/lanes/CB4/k',S+'/lanes/CB2/r',R+'/rebuild/candidates/manual/naming/link_first/agents/A/WIP/ED4'):
    for p in glob.glob(base+'/*/rows.txt')+glob.glob(base+'/*/ROWS.txt'):
        k=p.split('/')[-2]
        if k in ship or '_VAR_' in k or '_VBCOPY' in k: continue
        r=set(re.findall(r'\b[0-9a-f]{8}\b',open(p,errors='replace').read().lower()))
        if r and k not in K: K[k]=(p,r)
for k,(p,r) in sorted(K.items(),key=lambda x:-len(x[1][1])):
    cl={cls(sym.get(a)) for a in r}-{''}
    hit=sorted(c for c in cl if c in tab)
    st=collections.Counter(last.get(a,('-','free')) for a in r)
    print(k,len(r),'open tables of its classes',sum(len(tab[c]) for c in hit),','.join(hit)[:110],'| claims',dict((x[0]+' '+x[1],n) for x,n in st.most_common(3)),'|',p.replace(S,'')[:30])
