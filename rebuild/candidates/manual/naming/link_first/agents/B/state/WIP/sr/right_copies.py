"""right_copies.py : for every STRONG_LIST address, landed objects that DEFINE a copy of it under its right (proposed, else current) spelling.
Neither bind.tsv nor HIDDEN.tsv shows them. A pick-any copy must be IDENTICAL to the home; a strong one is a duplicate definition.
Source: the object symbol cache (it does not say strong or pick-any: grade the row to see). -> $S/sr/RIGHT_COPIES.tsv"""
import csv,os,collections
csv.field_size_limit(10**9); S=os.environ.get('S','/opt/fable_lane'); q=csv.QUOTE_NONE
self_={l.split('\t')[0]:l.split('\t')[1] for l in open(S+'/wt_coord/rebuild/oracles/self_symbols.tsv',encoding='utf-8') if '\t' in l}
right=collections.defaultdict(set); lane={}; known=collections.defaultdict(set); src={}
for i in range(1,13):
    p={}; f=f'{S}/sr/SR{i}/PROPOSALS.tsv'
    if os.path.exists(f): p={r['address']:r['proposed'] for r in csv.DictReader(open(f),delimiter='\t',quoting=q)}
    for r in csv.DictReader(open(f'{S}/sr/SR{i}/ROUTE_ROWS.tsv'),delimiter='\t'):
        a=r['address']; lane[a]=i; known[a].add(r['caller']); s=p.get(a) or self_.get(a)
        if s and s.startswith('?'): right[s].add(a); src[a]='proposed' if p.get(a) else 'current'
newest={}
for e in os.scandir(S+'/orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in newest or m>newest[a][0]: newest[a]=(m,e.path)
H=set()
for a,(m,p) in newest.items():
    for l in open(p,encoding='utf-8',errors='replace'):
        k,_,s=l.rstrip('\n').partition('\t')
        if k!='U' and s in right:
            for t in right[s]:
                if a!=t: H.add((t,f'SR{lane[t]}',a,'caller' if a in known[t] else 'other',src[t],s))
with open(S+'/sr/RIGHT_COPIES.tsv','w') as o:
    o.write('address\tlane\trow\trow_is\tspelling_from\tspelling\n'); [o.write('\t'.join(h)+'\n') for h in sorted(H)]
c=collections.Counter(h[0] for h in H); print('addresses',len(lane),'with a copy elsewhere',len(c),'copies',len(H),collections.Counter(h[3] for h in H)); print('by lane',sorted(collections.Counter(h[1] for h in H).items(),key=lambda x:int(x[0][2:]))); print('most',c.most_common(8))
print('SR11 check:',sorted(h[2] for h in H if h[0]=='006e8520'),[h[2] for h in H if h[2] in('0095b820','0096c2e0')])
