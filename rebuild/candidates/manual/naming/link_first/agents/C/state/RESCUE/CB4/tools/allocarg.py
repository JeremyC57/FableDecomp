"""allocarg.py : landed homes whose STL container has no allocator argument -> S/research/ALLOC_ARG.tsv"""
import re,os,glob,pickle,collections,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB4/'
exec(open(L+'r/ownna.py').read().split('S={}')[0])
SELF={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t'); SELF.setdefault(c[0],c[1])
D={l.split('\t')[0]:l.split('\t')[2] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace') if l.count('\t')>2}
PDB=collections.defaultdict(list)
for f in ('egor','fablewin'):
    for l in open(f'ghidra_out/{f}_pdb_names.tsv',errors='replace'):
        c=l.rstrip('\n').split('\t')
        if len(c)>1: PDB[c[1]].append(f+' '+c[0])
for l in open('ghidra_out/egod_carved_names.tsv',errors='replace'):
    for x in l.rstrip('\n').split('\t'):
        if x.startswith('?'): PDB[x].append('egod')
# loose key: a name with every allocator argument taken out, so that a landed name meets its PDB form
def key(s):
    return re.sub(r'V\?\$allocator@.*?@std@@','',re.sub(r'\?\$allocator','?$allocator',s)).replace('@','')
K=collections.defaultdict(set)
for s in PDB:
    if any('?$'+c+'@' in s for c in C): K[key(s)].add(s)
P=pickle.load(open(sorted(glob.glob(L+'r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
U=collections.defaultdict(set)
for k,v in P.items():
    if k.endswith('#self'): continue
    for q in v: U[q[1]].add(k)
kits=collections.defaultdict(set)
src=open(S+'research/overlap.py').read(); g={}
import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(src,g)
for a,s in g['W'].items():
    for b,k in s: kits[a].add(b+':'+k)
R=[]
for a,s in sorted(SELF.items()):
    if not bad(s): continue
    h=sorted(K.get(key(s),()))
    n=' / '.join(f'{x} ({", ".join(PDB[x])})' for x in h) if h else 'descriptive'+(' ['+D[a]+']' if a in D else '')
    R.append((a,s,n,' '.join(sorted(U.get(a,()))) or '-',' '.join(sorted(kits.get(a,()))) or '-'))
with open(S+'research/ALLOC_ARG.tsv','w') as f:
    f.write('row\tname_now\tpdb_name_or_descriptive\tcallers\topen_kit\n')
    for r in R: f.write('\t'.join(r)+'\n')
print(len(R),'rows; PDB form',sum(1 for r in R if not r[2].startswith('descriptive')),'; no landed caller',sum(1 for r in R if r[3]=='-'),'; in an open kit',sum(1 for r in R if r[4]!='-'))
print(len({c for r in R for c in r[3].split() if c!='-'}),'distinct callers')
