# holds.py <run>: land_check's per-row holds by hand against the repo (/home/user/FableDecomp): T3 columns address / unit, live locks, open claims
import sys,re,os,collections
R='/home/user/FableDecomp'; S=os.environ['S']; run=sys.argv[1]
A=[l.strip().lower() for l in open(f'{run}/rows.txt') if l.strip()]
q=[l.split('\t') for l in open(R+'/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv').read().splitlines()[1:]]
m=collections.defaultdict(list)
for r in q:
    if len(r)>2:
        for x in {r[1].lower().replace('0x','')}|{x.lower() for x in re.findall(r'0x([0-9a-fA-F]{8})',r[1]+' '+r[2])}: m[x].append(r[0])
newest={}
for l in open(R+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv').read().splitlines():
    f=l.split('\t')
    if len(f)>4: newest[(f[1],f[2])]=f
out=[]
for a in A:
    if a in m: out.append(f'{a} T3 {",".join(m[a])}')
    o=f'{S}/w22/nflocks/{a}/owner'
    if os.path.exists(o) and open(o).read().strip()!='released': out.append(f'{a} lock')
    for f in newest.values():
        if f[4] not in('done','released') and re.search('0x'+a,f[2],re.I): out.append(f'{a} open claim {f[2][:60]}')
print('\n'.join(out) if out else f'holds by hand: no T3 line, live lock or open claim names any of the {len(A)} rows')
