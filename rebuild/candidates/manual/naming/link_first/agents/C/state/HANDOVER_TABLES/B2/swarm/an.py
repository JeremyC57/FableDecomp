from deps import *
import tempfile
# 1 dropped rows and what waits for them
LAT=tsv(O+'LATER.tsv')
print('== LATER rows that rest on a GETSUBDEF kit')
c=C.Counter()
for r in LAT:
    m=re.search(r'done by (C_\w+)',r['reason'] or '')
    if m:c[m[1]]+=1;print(r['address'],r['reason'][:110],'DROPPED' if r['address'] in DROPPED.get(m[1],[()])[0] else '')
print(c)
# 2 needs with no shared file
F={k:ED[k] for k in ALL}
print('== needs without a shared file (after the moves)')
IT=C.defaultdict(list)
for r in tsv(O+'KIT_ITEMS.tsv'):IT[r['kit']].append((r['kind'],r['item']))
for k in SEQ:
    for n in sorted(NEED[k]):
        if LANE[k] in '34' or LANE[n] in '34':
            sh=F[n]&F[k];old=OED[n]&OED[k]
            if not sh:print(k,'needs',n,'| shared in the order:',sorted({fa(f) or os.path.basename(f) for f in old})[:12])
# 3 thin/host
print('== host in A, thin row in B')
def hostof(f,t):return {x for x in direct(f,t) if isrc(x)}
own=C.defaultdict(set)
for k in ALL:
    for f in ED[k]:own[f].add(k)
for k in ALL:
    for f in ED[k]|JO[k]:
        if isrc(f):
            for h in hostof(f,text(k,f) or head(f)):
                for j in own.get(h,()):
                    if j!=k and k not in own.get(h,()) and j not in LANDED and (LANE[j] in '34' or LANE[k] in '34'):print('host',fa(h),j,'thin',fa(f),k,'joined' if f in JO[k] else 'edited')
