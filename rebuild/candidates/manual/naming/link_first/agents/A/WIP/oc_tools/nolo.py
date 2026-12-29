import glob,re,csv,collections
lo={l.split()[0] for l in open('rebuild/oracles/link_order.txt') if l.strip() and l[0]!='#'}
inc=re.compile(r'^\s*#include\s+"[^"]*src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',re.M)
rows={}
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    a=f[-12:-4]; t=open(f,encoding='utf-8',errors='replace').read(); rows[a]=inc.findall(t)
miss=[a for a in rows if a not in lo]; thin=[a for a in miss if rows[a]]; plain=sorted(a for a in miss if not rows[a])
print('files',len(rows),'lines',len(lo),'no line',len(miss),'thin',len(thin),'plain without line',len(plain)); print(collections.Counter(a[:4] for a in plain).most_common(12)); print(plain[:12])
r=lambda a:[r for r in rows.get(a,[])]
print('lines that are thin',sum(1 for a in lo if rows.get(a)),'lines without a file',len([a for a in lo if a not in rows]))
from itertools import islice
T=[l.rstrip('\n').split('\t') for l in open('rebuild/candidates/manual/naming/link_first/agents/C/state/LEAFHOME_COPIES.tsv') if l[0]!='#'][1:]
print(collections.Counter((x[0],x[1],x[2]) for x in T))
nj=[x for x in T if x[2] not in ('ROW FIRST','home first')]
def base(a):
    s=set()
    while a not in lo and rows.get(a) and a not in s: s.add(a); a=rows[a][0]
    return a
c=collections.Counter()
for x in nj:
    if x[0]!='ANY': continue
    ro=base(x[3]); ho=[base(h) for h in x[4].split(',')]
    c['row %s home %s'%(ro in lo, any(h in lo for h in ho))]+=1
print(c)
pos={l.split()[0]:i for i,l in enumerate(l for l in open('rebuild/oracles/link_order.txt') if l.strip() and l[0]!='#')}
rf=[]
for x in nj:
    if x[0]!='ANY': continue
    ro=base(x[3]); ho=[base(h) for h in x[4].split(',')]; ho=[h for h in ho if h in pos]
    if ro in pos and ho:
        if ro in ho: rf.append((x[3],x[4],'SAME FILE',x[6][:60]))
        elif pos[ro]<min(pos[h] for h in ho): rf.append((x[3],x[4],'ROW FIRST',x[6][:60]))
print('of the 161 row first or same file',len(rf)); [print(*r) for r in rf]
print([ (x[3],x[4],x[6][:60]) for x in nj if x[0]=='ANY' and not (base(x[3]) in pos and any(base(h) in pos for h in x[4].split(',')))])
nl=[]
for a in plain:
    f=glob.glob('rebuild/src/compiled/%s/%s/*%s.cpp'%(a[:2],a[2:4],a))[0]; t=open(f,encoding='utf-8',errors='replace').read()
    if 'Toolchain-library' in t or 'toolchain' in t.lower(): continue
    nl.append((a,f.split('/')[-1][:70]))
print('NOLIB',len(nl)); [print(*x) for x in nl]
