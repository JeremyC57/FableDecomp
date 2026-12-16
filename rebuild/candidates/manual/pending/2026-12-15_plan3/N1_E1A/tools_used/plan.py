# plan.py: for each E1 address (rtti_identified, rtti ??_G/??_E), pick one landed emitter row that defines the ??_G and the class ??_7 (vptr-storing), from the orphan cache
import json,os,re,collections,sys
S=os.environ['S']; R='/home/user/FableDecomp'
rec=json.load(open(S+'/census/out/census/_obj_rec.json'))
e1={a:r['rtti'] for a,r in rec.items() if r.get('status')=='rtti_identified' and r.get('rtti','')[:4] in ('??_G','??_E')}
ex=set()
for l in open(R+'/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv'):
    p=l.split('\t')
    if len(p)>1: ex|={x.lower() for x in re.findall(r'0x([0-9A-Fa-f]{8})',p[1])}
for f in [R+'/rebuild/candidates/manual/naming/plan3/kits/K02b.tsv']:
    ex|={l.split('\t')[0].lower() for l in open(f) if re.match(r'[0-9a-fA-F]{8}\t',l)}
th=R+'/rebuild/candidates/manual/pending/2026-12-15_plan3/CENSUS_LINK/TWO_HOMES_TRIAGE.tsv'
if os.path.exists(th): ex|=set(re.findall(r'\b([0-9a-f]{8})\b',open(th).read().lower()))
gname=lambda n: '??_G'+n[4:] if n.startswith('??_E') else n
cls=lambda n: n[4:].split('@@')[0]
want={gname(n) for n in e1.values()}; vt={'??_7'+cls(gname(n))+'@@6B@' for n in e1.values()}
defs=collections.defaultdict(set); latest={}
for f in sorted(os.listdir(S+'/orphan_cache')):
    row=f[:8]; latest[row]=f
for row,f in latest.items():
    D=set(l[2:].strip() for l in open(S+'/orphan_cache/'+f) if l.startswith('D\t'))
    for s in D & (want|vt): defs[s].add(row)
out=open(S+'/e1m/plan.tsv','w'); c=collections.Counter()
for a,n in sorted(e1.items()):
    g=gname(n); v='??_7'+cls(g)+'@@6B@'
    if a in ex: c['excluded']+=1; out.write(f'{a}\t{g}\t-\texcluded\n'); continue
    em=sorted(defs.get(g,set())); emv=[r for r in em if r in defs.get(v,set())]
    if not em: c['no_emitter']+=1; out.write(f'{a}\t{g}\t-\tno_emitter\n'); continue
    pick=(emv or em)[0]; k='vptr' if emv else 'novptr'
    c[k]+=1; out.write(f'{a}\t{g}\t{pick}\t{k}\n')
print(dict(c))
