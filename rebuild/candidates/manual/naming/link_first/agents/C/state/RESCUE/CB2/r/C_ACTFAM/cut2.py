# order 3 of the ACTION group: components of tables by shared rows, without what C_ACTION_1.._4 and the other builders hold; cuts lists of <= 85 rows for the tool
import collections,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/'
T=[l.rstrip('\n').split('\t') for l in open(S+'research/sweep/GROUPS2.tsv')]; T=[q for q in T if len(q)>9 and q[2]=='ACTION']
mine=set()
for t in ('act1','act2'):
    for l in open(S+'lanes/CB2/tt/%s.tsv'%t): mine|=set(l.rstrip('\n').split('\t')[3].split(','))
for k in (1,2,3,4):
    mine|={f[-12:-4] for d in ('e','hand') for f in glob.glob(R+'C_ACTION_%d/%s/*.cpp'%(k,d))}
oth={}
for f in glob.glob(S+'lanes/CB[134]/in/C_*/rows.txt'):
    k=f.split('/')[-2]
    if os.path.exists(S+'codex_review/kits/%s/logs/GATES_PASS'%k): continue
    for r in open(f).read().split(): oth.setdefault(r[-8:].lower(),k)
KR=set('0096ff10 00970240 009702d0 00970370 009704d0 00970500 00970530 00923e10 00923ec0 009253c0 00925cb0 00924c70'.split())
p={}
def F(x):
    while p.setdefault(x,x)!=x: x=p[x]
    return x
for q in T:
    for r in q[9].split(','): p[F(r)]=F(q[5])
C=collections.defaultdict(list)
for q in T: C[F(q[5])].append(q)
ok=[]; out=collections.Counter()
for v in C.values():
    rs={r for q in v for r in q[9].split(',')}
    o=min(q[0] for q in v)
    if rs&mine: out['mine']+=len(rs-mine); 
    elif rs&KR or any('Kraken' in q[6] or 'Summoner' in q[6] or 'Tentacle' in q[6] for q in v): out['anon']+=len(rs)
    elif rs&set(oth): out['other builder '+','.join(sorted({oth[r] for r in rs if r in oth}))]+=len(rs)
    elif o!='3': out['order '+o]+=len(rs); print('order',o,[q[6] for q in v],sorted(rs))
    else: ok.append((v,sorted(rs)))
print(out)
ok.sort(key=lambda x:(max(int(q[7]) for q in x[0]),-len(x[1]),x[0][0][6]))
n=3; cur=[]; cr=set(); L=[]
for v,rs in ok:
    if cr and len(cr|set(rs))>85: L.append((cur,cr)); cur=[]; cr=set()
    cur=cur+v; cr|=set(rs)
L.append((cur,cr))
for i,(v,rs) in enumerate(L,3):
    with open(S+'lanes/CB2/tt/act%d.tsv'%i,'w') as f:
        for q in v: f.write('\t'.join((q[5],q[6],q[7],q[9]))+'\n')
    print('act%d'%i,len(v),'tables',len(rs),'rows',collections.Counter(q[7] for q in v))
