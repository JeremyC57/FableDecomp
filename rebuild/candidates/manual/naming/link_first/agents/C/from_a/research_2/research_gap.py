import os,re,json,collections,gzip,glob
# usage: S=<your scratch> python3 research_gap.py ; first: python3 tools/decomp_pipeline/naming_status.py --out $S/prog_now
import subprocess
S=os.environ['S']; when=set()
_land=False
for _l in subprocess.run(['git','log','--no-merges','--format=@%s','--name-only','83b8c40e2a..HEAD','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'):
    if _l.startswith('@'): _land=_l.startswith('@land'); continue
    _m=re.search(r'_([0-9a-f]{8})\.cpp$',_l)
    if _land and _m: when.add(_m[1])
N='rebuild/candidates/manual/naming/link_first/'; R=N+'name_risk/research/'
H=re.compile(r'(?<![0-9a-fA-F])(?:0x)?(00[0-9a-fA-F]{6}|01[0-2][0-9a-fA-F]{5})(?![0-9a-fA-F])')
def ads(s): return {m.lower() for m in H.findall(re.sub(r'_(?=0[01][0-9a-f]{6})',' ',s))}
def rd(p): return (gzip.open(p,'rt',errors='replace') if p.endswith('.gz') else open(p,errors='replace')).read().split('\n')
auto=collections.defaultdict(set);hand=collections.defaultdict(set);opn=collections.defaultdict(set); tgt=set(); names=set()
for d in [R+'RS%d'%i for i in range(1,7)]+sorted(glob.glob(N+'agents/C/plans/C?')):
    src=d[-3:].strip('/')
    for f in glob.glob(d+'/EDITS.tsv*'):
        for l in rd(f)[1:]:
            p=l.split('\t')
            if len(p)<5: continue
            (hand if p[1].startswith('hand') else auto) 
            for a in ads(p[2]): (hand if 'hand' in p[1] else auto)[a].add(src)
            if len(p)>5: tgt|=ads(p[5])
            names.add(p[3]); names.add(p[4])
    for f in glob.glob(d+'/PROVEN.tsv')+glob.glob(d+'/RESULTS.tsv'):
        for l in rd(f)[1:]:
            v=l.upper()
            if 'PROVEN' in v or f.endswith('PROVEN.tsv'):
                for a in ads('\t'.join(l.split('\t')[:3])): auto[a].add(src+'p')
    for f in glob.glob(d+'/OPEN.tsv'):
        for l in rd(f)[1:]:
            for a in ads(l): opn[a].add(src)
# B plans and C unlanded kits / handover
bp=set(); 
for w,_,fs in os.walk(N+'agents/B'):
    for f in fs:
        if re.search(r'_[0-9a-f]{8}\.(cpp|patch|diff)$',f): bp.add(re.search(r'_([0-9a-f]{8})\.',f)[1])
        elif re.match(r'[0-9a-f]{8}\.',f): bp.add(f[:8])
        elif f in('HAND.tsv','rows.txt','ROWS.txt','EDITS.tsv') : 
            for l in rd(w+'/'+f): bp|=ads(l.split('\t')[0])
own={}
for l in open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)<5 or p[1] not in 'ABC': continue
    for a in p[2].split(','):
        a=a.strip().lower().replace('0x','')
        if re.fullmatch('[0-9a-f]{8}',a): own[a]=(p[1],p[4])
C={a for a,v in own.items() if v==('C','claimed')}
A={l.split('\t')[0] for l in open(R+'editors/ROWS.tsv').read().split('\n')[1:] if l}
T={l.split('\t')[0] for l in open(R+'editors/ROWS_TABLES_B.tsv').read().split('\n')[1:] if l}
q=set()  # rows of queued kits: fill in from the queue
def cl(a):
    if a in auto: return 'edit tested/scripted'
    if a in hand: return 'by hand: instruction'
    if a in bp: return 'B plan/draft'
    if a in opn: return 'open question'
    return 'NOTHING'
for n,s in (('A',A|T-C),('C',C)):
    s=(s-C if n=='A' else s)-when-q
    print(n,len(s),collections.Counter(cl(a) for a in s))
    if n=='C': json.dump(sorted(a for a in s if cl(a)=='NOTHING'),open(S+'/gap_C.json','w'))
    else: json.dump(sorted(a for a in s if cl(a)=='NOTHING'),open(S+'/gap_A.json','w'))
# open addresses of the whole tree
pl=set(auto)|set(hand)|bp|set(opn)|tgt
O=[l.split('\t') for l in open(S+'/prog_now/OPEN.tsv').read().split('\n')[1:] if l]
res=collections.defaultdict(collections.Counter); gap=[]
for p in O:
    st=p[1]; a=p[0]; users=ads(p[11]) if len(p)>11 else set()
    k='self has plan' if a in (set(auto)|set(hand)) else 'target of an edit' if a in tgt else 'all users planned' if users and users-{a}<=(set(auto)|set(hand)|bp) else 'some users planned' if users&pl else 'open question' if a in opn else 'NOTHING'
    res[st][k]+=1
    if k in('NOTHING','some users planned') and st.startswith('split'): gap.append((a,st,k,len(users),p[8]))
for s,c in res.items(): print(s,sum(c.values()),dict(c))
json.dump(gap,open(S+'/gap_split.json','w'))
print(collections.Counter((g[2],g[4]) for g in gap))
