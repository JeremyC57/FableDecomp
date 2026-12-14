# reconcile.py : every census unit is in exactly one committed group (FORMS.tsv / g01) or on exactly one NOT_APPLIED line; and Codex's
# NEW_NAMES / DESCRIPTIVE / REGISTRY_* / LABELS addresses against what the groups carry. -> top/RECONCILE.md
import os,glob,csv,collections,re
S=os.environ['S']; R='/home/user/FableDecomp'; P=R+'/rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/'; N=P+'naming/'
cen=[c['unit_dir']+'/'+c['unit'] for c in csv.DictReader(open(P+'verify/respell_census.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE)]
app={}
for d in sorted(glob.glob(N+'g[0-9][0-9]')):
    g=os.path.basename(d)
    if os.path.exists(d+'/FORMS.tsv'):
        for l in open(d+'/FORMS.tsv').read().splitlines()[1:]:
            q=l.split('\t')
            if q[3]!='-': app.setdefault(q[3],[]).append(g)
for u in ('respell/006ca400','respell/00784260','respell/00890a20','respell/00784690','respell/00890a80'): app.setdefault(u,[]).append('g01')
na=collections.defaultdict(list)
for l in open(S+'/naming/top/NOT_APPLIED.tsv').read().splitlines()[1:]:
    q=l.split('\t'); na[q[0]].append(q[2])
both=[u for u in cen if u in app and u in na and not na[u][0].startswith('LANDED_G01')]; none=[u for u in cen if u not in app and u not in na]; multi=[u for u in cen if len(app.get(u,[]))>1 or len(na.get(u,[]))>1]
out=['# Reconciliation (2026-12-14)','',f'- Census units: {len(cen)}. Applied in a group: {sum(1 for u in cen if u in app)}. On a NOT_APPLIED line: {sum(1 for u in cen if u in na and u not in app)}.',
     f'- In both: {len(both)} {both[:5]}. In neither: {len(none)} {none[:8]}. Listed more than once: {len(multi)} {multi[:5]}.','']
# renamed addresses the groups carry (self + callee), and descriptive adds
ren=collections.defaultdict(set); selfnew={}; dadd=set(); 
for d in sorted(glob.glob(N+'g[0-9][0-9]')):
    for l in open(d+'/RENAMES.tsv').read().splitlines()[1:]:
        q=l.split('\t')
        for n in q[4].split(' | '):
            if n: ren[q[1]].add(n)
    if os.path.exists(d+'/DESCRIPTIVE.tsv'):
        for l in open(d+'/DESCRIPTIVE.tsv').read().splitlines()[1:]:
            q=l.split('\t')
            if q[0] in ('add','replace'): dadd.add((q[1],q[2]))
selfs={}
for l in open(R+'/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>1: selfs[q[0]]=q[1]
tab=collections.defaultdict(set)
for l in open(R+'/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>=3: tab[q[1]].add(q[0])
desc=set(tuple(l.split('\t')[:2]) for l in open(R+'/rebuild/oracles/descriptive_names.tsv').read().splitlines()[1:])
A=re.compile(r'\?A0x[0-9a-f]{8}'); an=lambda s:A.sub('?A0x',s)
def state(a,sym):
    if any(an(sym)==an(n) for n in ren.get(a,())): return 'carried by a group'
    if an(selfs.get(a,''))==an(sym) or any(an(sym)==an(s) for s in tab.get(a,())): return 'already at HEAD (repo spelling equals it)'
    return 'not carried'
for name,cols in (('NEW_NAMES.tsv',(0,1)),('DESCRIPTIVE.tsv',(0,1)),('LABELS.tsv',(0,1))):
    c=collections.Counter(); rows=[l.split('\t') for l in open(P+name).read().splitlines()[1:]]
    for q in rows: c[state(q[cols[0]].lower(),q[cols[1]])]+=1
    extra=''
    if name=='DESCRIPTIVE.tsv': extra=f"; registry lines now in descriptive_names.tsv for the same (address, symbol): {sum(1 for q in rows if (q[0].lower(),q[1]) in desc)}"
    out.append(f'- Codex {name} ({len(rows)} lines): '+', '.join(f'{v} {k}' for k,v in c.most_common())+extra)
for name in ('REGISTRY_REMOVE.tsv','REGISTRY_REPLACE.tsv'):
    rows=[l.split('\t') for l in open(P+name).read().splitlines()[1:]]; c=collections.Counter()
    for q in rows:
        a=q[0].lower(); c['registered guess gone from descriptive_names.tsv' if (a,q[1]) not in desc else 'registered guess still in descriptive_names.tsv']+=1
    out.append(f'- Codex {name} ({len(rows)} lines): '+', '.join(f'{v} {k}' for k,v in c.most_common()))
out+=['','LABELS.tsv / NEW_NAMES.tsv lines "not carried" are mostly the 128 new rows of pass 33 themselves (not in-place respells: they land with their rows, not with the naming groups) and the units in NOT_APPLIED.']
open(S+'/naming/top/RECONCILE.md','w').write('\n'.join(out)+'\n'); print('\n'.join(out))
