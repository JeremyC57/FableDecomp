import re,collections,bisect
N={}
for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    p=l.rstrip('\n').split('\t')
    if re.match('^00[0-9a-f]{6}$',p[0]) and len(p)>1 and p[1]: N[int(p[0],16)]=p[1]
# all function starts, so a missing row between two cannot hide a neighbour
F=set(N)
for l in open('rebuild/oracles/auto-re-candidates.tsv',encoding='utf-8',errors='replace'):
    m=re.match('^(00[0-9a-f]{6})\t',l)
    if m: F.add(int(m.group(1),16))
F=sorted(F)
def cls(n):
    m=re.match(r'\?\?(?:0|1|_G|_E)(.*?@@)',n); return m and m.group(1)
ct=collections.defaultdict(list); g={}; dt={}
for a in sorted(N):
    m=cls(N[a])
    if N[a].startswith('??0') and not re.search(r'@@[QIA]AE@ABV?U?\d*@@Z$',N[a]): ct[m].append(a)
    if N[a].startswith('??_G'): g[m]=a
    if N[a].startswith('??1'): dt[m]=a
def nxt(a): return F[bisect.bisect_right(F,a)]
for lo,hi,nm in((0x401000,0x5f0000,'game, size part'),(0x5f0000,0x994000,'game, speed part'),(0x994000,0xbfe000,'engine'),(0xc08000,0xc3c000,'libpk'),(0xc44000,0xc4c000,'libpk 2nd'),(0x401000,0xbfe000,'ALL GAME')):
    c=collections.Counter()
    for m,cs in ct.items():
        if m in g and lo<=g[m]<hi:
            near=[x for x in cs if abs(x-g[m])<0x8000]
            if not near: c['constructor far away']+=1; continue
            c['next' if any(nxt(x)==g[m] for x in near) else 'one between' if any(nxt(nxt(x))==g[m] for x in near) else 'apart']+=1
    print('%-18s'%nm,dict(c))
