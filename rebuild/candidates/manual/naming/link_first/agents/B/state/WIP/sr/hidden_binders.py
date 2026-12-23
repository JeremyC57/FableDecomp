"""hidden_binders.py : for every STRONG_LIST address, landed objects that reference or define a wrong spelling of it but that the binder index and ROUTE_ROWS do not list.
Source: orphan_cache (all defined / undefined names per compiled row). -> $S/sr/HIDDEN.tsv"""
import csv,glob,os,collections,re
csv.field_size_limit(10**9); S='/opt/fable_lane'; O=S+'/wt_coord/rebuild/oracles/'; q=csv.QUOTE_NONE
self_={l.split('\t')[0]:l.split('\t')[1] for l in open(O+'self_symbols.tsv',encoding='utf-8') if '\t' in l}
tgt=collections.defaultdict(set)
for l in open(O+'reloc_bindings.tsv',encoding='utf-8'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1: tgt[p[0]].add(p[1])
lane={}; known=collections.defaultdict(set); wrong=collections.defaultdict(set); prop={}
for i in range(1,13):
    f=f'{S}/sr/SR{i}/PROPOSALS.tsv'
    if os.path.exists(f):
        for r in csv.DictReader(open(f),delimiter='\t',quoting=q): prop[r['address']]=r['proposed']
    for r in csv.DictReader(open(f'{S}/sr/SR{i}/ROUTE_ROWS.tsv'),delimiter='\t'):
        a=r['address']; lane[a]=i; known[a].add(r['caller'])
        for s in (r['caller_spelling'],): 
            if s and s!='-' and s!=prop.get(a): wrong[s].add(a)
for l in open(S+'/p9_b7/bind.tsv'):
    s,t,rows=l.rstrip('\n').split('\t')
    if t in lane: known[t]|=set(rows.split(','))
    if t in lane and s!=self_.get(t) and s!=prop.get(t): wrong[s].add(t)
for s,ts in tgt.items():
    for t in ts:
        if t in lane and s!=self_.get(t) and s!=prop.get(t): wrong[s].add(t)
for a in lane:
    s=self_.get(a)
    if s and prop.get(a) and s!=prop[a]: wrong[s].add(a)     # the old self goes away
allself=collections.defaultdict(set)
for a,s in self_.items(): allself[s].add(a)
newest={}
for e in os.scandir(S+'/orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in newest or m>newest[a][0]: newest[a]=(m,e.path)
hits=[]
for a,(m,p) in newest.items():
    for l in open(p,encoding='utf-8',errors='replace'):
        k,_,s=l.rstrip('\n').partition('\t')
        if s in wrong:
            for t in wrong[s]:
                if a!=t and a not in known[t]: hits.append((t,f'SR{lane[t]}',a,'references' if k=='U' else 'defines',s,'shared' if len(tgt.get(s,set())|allself.get(s,set()))>1 else 'only'))
with open(S+'/sr/HIDDEN.tsv','w') as o:
    o.write('address\tlane\trow\tkind\tspelling\tspelling_targets\n'); [o.write('\t'.join(h)+'\n') for h in sorted(set(hits))]
H=set(hits); print('objects read',len(newest),'landed rows',len(self_),'| wrong spellings',len(wrong),'| hits',len(H),'on',len({h[0] for h in H}),'addresses')
print(collections.Counter((h[3],h[5]) for h in H)); print('by lane, unambiguous spelling:',sorted(collections.Counter(h[1] for h in H if h[5]=='only').items(),key=lambda x:int(x[0][2:])))
print('check 004ae8a0:',[h[:4] for h in H if h[2]=='004ae8a0'])
A=set(re.findall(r'\b0[0-9a-f]{7}\b',open(S+'/p7_inflight/A_INFLIGHT.txt').read())); print('held by A:',len({h[2] for h in H if h[2] in A and h[5]=='only'}))
