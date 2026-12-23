import csv,sys,os,re,collections as C
S=os.environ['S'];O=S+'/lanes/LK2/out4/'
R=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
claims={}
for l in open(S+'/wt_coord/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    w=l.rstrip('\n').split('\t')
    if len(w)>4 and w[2].lower().startswith('0x'):
        claims[w[2][2:].lower().zfill(8)]=(w[1],w[4])
def own(a):
    c=claims.get(a); return c[0] if c and c[1]=='claimed' else 'free'
mv=R(O+'cut/moved.tsv'); print('moved by reason',C.Counter(r['why'] for r in mv))
sh=R(O+'cut/shared.tsv'); print('shared names',len(sh),'rows',sum(len(r['rows'].split()) for r in sh))
uses=C.Counter(r['name'] for r in mv)
kind=C.Counter()
for r in sorted(sh,key=lambda r:-uses[r['name']])[:45]:
    rows=r['rows'].split(); print(uses[r['name']],len(rows),dict(C.Counter(own(a) for a in rows)),r['name'][:110],rows[:3])
allr=[a for r in sh for a in r['rows'].split()]; print('claims on shared rows',C.Counter(own(a) for a in allr),len(set(allr)))
al=[l.strip() for l in open(O+'cut/alias.rsp')]; print('alias',len(al),al[1][:200])
P=[re.match(r'"?/ALTERNATENAME:"?([^=]+)=([^"]+)"?',l,re.I) for l in al]; P=[(m[1],m[2]) for m in P if m]
print('pairs',len(P),'targets',len(set(b for a,b in P)),'to __lkfn',sum(b.startswith('__lk') for a,b in P))
json=None
tb=R(O+'cut/tables_norightcopy.tsv'); print('tables',len(tb),C.Counter(r['verdict'] for r in tb),C.Counter(r['in_the_link'] for r in tb).most_common(5))
print(C.Counter(re.sub(r'^slot \d+: \S+: ','',re.sub(r'retail [0-9a-f]{8}','retail X',r['first_wrong_slot']))[:60] for r in tb).most_common(12))
