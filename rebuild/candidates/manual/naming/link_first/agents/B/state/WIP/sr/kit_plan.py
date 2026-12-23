"""kit_plan.py : join the research kit groups that share a landed row; -> KIT_GROUPS.tsv"""
import re,csv,collections,os
S='/opt/fable_lane'; R='/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/B/state/STRONG/research/'
par={}
def f(x):
    par.setdefault(x,x)
    while par[x]!=x: par[x]=par[par[x]]; x=par[x]
    return x
def u(a,b): par[f(a)]=f(b)
G=collections.OrderedDict(); hdr=collections.defaultdict(set)
for i in range(1,13):
    prop=[l.split('\t') for l in open(R+f'SR{i}/PROPOSALS.tsv').read().split('\n')[1:] if l.strip()]
    seen=set()
    for r in csv.DictReader(open(R+f'SR{i}/ROUTES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
        a=r['address'].lower(); g=f"SR{i}:{(r['kit_group'] or '?').strip().split(' ')[0].strip(',;') or '?'}"
        if g.endswith(':?') or g.endswith(':-'): g=f'SR{i}:{a}'
        d=G.setdefault(g,dict(homes=set(),rows=set(),hdr=set(),tried=collections.Counter(),block=set()))
        d['homes'].add(a); seen.add(a); ad={a}|set(re.findall(r'\b00[0-9a-f]{6}\b',(r['caller'] or '').lower())); d['rows']|=ad
        d['hdr']|=set(re.findall(r'[\w/]+\.h\b',r['files_and_headers'] or '')); d['tried'][(r['tried'] or '?').split(' ')[0][:14]]+=1
        b=(r['blockers'] or '').strip()
        if b and b not in '-none': d['block'].add(b[:70])
    for p in prop:
        if p[0].lower() not in seen: G.setdefault(f'SR{i}:{p[0].lower()}',dict(homes={p[0].lower()},rows={p[0].lower()},hdr=set(),tried=collections.Counter({'no-caller':1}),block=set()))
for g,d in G.items():
    for a in d['rows']: u(g,a)
C=collections.defaultdict(list)
for g in G: C[f(g)].append(g)
infl=set(re.findall(r'\b0[01][0-9a-f]{6}\b',open(S+'/p7_inflight/A_INFLIGHT.txt').read().lower()))
out=[]
for k,gs in C.items():
    rows=set().union(*(G[g]['rows'] for g in gs)); homes=set().union(*(G[g]['homes'] for g in gs)); out.append((len(rows),len(homes),sorted({g.split(':')[0] for g in gs}),gs,sorted(rows&infl),sum((G[g]['tried'] for g in gs),collections.Counter()),sorted(homes)))
out.sort(key=lambda x:-x[0])
with open(S+'/sr/KIT_GROUPS.tsv','w') as o:
    o.write('rows\thomes\tlanes\tgroups\theld_by_A\ttried\thome_addresses\n')
    for x in out: o.write('\t'.join([str(x[0]),str(x[1]),','.join(x[2]),' '.join(x[3]),','.join(x[4]),';'.join(f'{a}={b}' for a,b in x[5].items()),','.join(x[6])])+'\n')
print('groups',len(G),'joined',len(out),'homes',sum(x[1] for x in out)); print('across lanes:')
for x in out:
    if len(x[2])>1: print(x[0],x[1],x[2],' '.join(x[3])[:260],'held',x[4])
print('largest'); 
for x in out[:14]: print(x[0],x[1],' '.join(x[3])[:200],dict(x[5]),'held',x[4])
print('held by A:',[(x[3][0],x[4]) for x in out if x[4]])
H=collections.Counter(h for d in G.values() for h in d['hdr']); print('headers used by most groups',H.most_common(14))
