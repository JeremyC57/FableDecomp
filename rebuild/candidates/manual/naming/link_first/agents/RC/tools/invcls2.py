import pickle,re,collections,glob,sys
S=sys.argv[1]; c,inarg,sdk=pickle.load(open(S+'/invcls.pkl','rb'))
N='rebuild/candidates/manual/naming/link_first/agents/NR'
res=set()
for f in glob.glob(N+'/NR*/PROPOSALS.tsv')+glob.glob(N+'/NR*/ROWS.tsv')+glob.glob(N+'/NR*/NAME_FIXES.tsv'):
    for l in open(f,errors='replace'):
        m=re.match(r'(?:0x)?([0-9a-fA-F]{8})\b',l)
        if m: res.add(m.group(1).lower())
desc={}
for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>2: desc[q[0].lower()]=(q[2],q[3] if len(q)>3 else '')
claim=set()
for f in glob.glob(S+'/p7_inflight/*.txt')+[S+'/assign.tsv']:
    claim|={x.lower() for x in re.findall(r'\b00[0-9a-f]{6}\b',open(f,errors='replace').read())}
std=re.compile(r'^(_|pair$|vector|list$|map$|set$|deque|allocator|basic_|less$|auto_ptr|std$|iterator|reverse_|char_traits|binder|unary|scoped_|shared_|boost)')
ds=re.compile(r'^(CBase(Pin|InputPin|OutputPin|Allocator|List|Filter|Dispatch|Renderer|Object|ReferenceClock|VideoRenderer|Control\w*|MediaFilter|PropertyPage)|C(Dynamic|Renderer|Transform|Pull|Pos|Source|Mem|Media|Enum|Factory|Unknown|AM|Aut|Crit|Async|Cmd|Deferred|Param|Imp|Image|Event|Msg|Ref|Disp|Combined|Generic)\w*)$')
rows=[]
for k,v in c.items():
    n=len(v); r=sum(a in res for a,_,_ in v); d=sum(a in desc for a,_,_ in v); cl=sum(a in claim for a,_,_ in v)
    kind='std' if std.match(k) else 'dshow?' if ds.match(k) and not re.search(r'_[0-9a-f]{8}$',k) else 'addr' if re.search(r'(?:^|_)(?:0x)?[0-9a-fA-F]{6,8}(?:_|$)',k) else 'plain'
    lk=sum(s in('standin','split_unknown','split_fixable','agree_unverified') for _,s,_ in v)
    lib=sum(0xC00000<=int(a,16)<0xCB0000 for a,_,_ in v)
    rows.append((k,kind,n,r,d,cl,lk,lib,min(a for a,_,_ in v),v[0][2]))
pickle.dump(rows,open(S+'/invcls2.pkl','wb'))
tot=collections.Counter(); 
for x in rows:
    k,kind,n,r,d,cl,lk,lib=x[:8]
    seen='NRlist' if r else 'claimed' if cl else 'described' if d>=n else 'open'
    tot[(kind,seen,'libpk' if lib>n/2 else 'game')]+=1; tot[(kind,seen,'rows '+('libpk' if lib>n/2 else 'game'))]+=n
for k,v in sorted(tot.items()): print(k,v)
op=[x for x in rows if x[1] in('addr','plain') and not x[3] and not x[5] and x[4]<x[2]]
print('open',len(op),'rows',sum(x[2] for x in op),'link rows',sum(x[6] for x in op))
import random; random.seed(1)
for x in random.sample(op,28): print(x[:9],x[9][:90])
