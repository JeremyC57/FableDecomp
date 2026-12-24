"""premiss.py ROWS REN PAIRS : (cwd = tree) landed rows outside the census cache whose text holds `Class::member` of an old name of the kit. respell_batch.residual_ok
keeps the table line of such a name without a word (C_R3PLAIN_1 17:42: ?Transfer@CPersistContext@@QAEXAAVC2DVector@@@Z), so bk.sh fills their census first."""
import sys,os,re,subprocess
sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP
rows=[l.split()[0] for l in open(sys.argv[1]) if l.strip()]; T=set()
for l in open(sys.argv[2]):
    m=re.match(r'([0-9a-f]{8})',l)
    if m: T.add(m.group(1))
for l in open(sys.argv[3]):
    for q in l.rstrip('\n').split('\t'):
        if re.fullmatch(r'[0-9a-f]{8}',q): T.add(q)
P_,miss=CP.pairs('.',os.environ['CENSUS_CACHE']); miss=set(miss)
X={P_[t+'#self'] for t in T if P_.get(t+'#self')}
for r in rows: X|={x for x,t in P_.get(r,[]) if t in T}
b=open('rebuild/build_candidates.ps1',encoding='utf-8',errors='replace').read(); src={}
for m in re.finditer(r"Address = '([0-9a-f]{8})'.*?Source = '([^']*)'",b,re.S): src['rebuild/src/compiled/'+m.group(2).replace('\\','/')]=m.group(1)
pats=set()
for x in X:
    d=subprocess.run(['llvm-undname',x],capture_output=True,text=True).stdout.strip().splitlines()
    m=(re.search(r'(\w+)::(~?\w+)\(',d[-1]) or re.search(r'(\w+)::(\w+)$',d[-1])) if d else None
    pats.add(r'\b%s::%s\b'%m.groups() if m else re.escape(x))
out=set(); pats=sorted(pats)
mf=[f for f,a in src.items() if a in miss]
rx=[re.compile(p) for p in pats]
for f in mf:
    try: t=open(f,encoding='utf-8',errors='replace').read()
    except OSError: continue
    if any(r.search(t) for r in rx): out.add(src[f])
sys.stderr.write('premiss: %d old names, %d rows without census, %d of them hold one\n'%(len(X),len(miss),len(out)))
print('\n'.join(sorted(out)))
