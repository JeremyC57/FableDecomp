"""base.py: shared loaders of C7 (read-only on the worktree W). Everything is read once and cached in data/."""
import csv, os, re, sys, collections, subprocess, struct, json, pickle
S='/tmp/claude-0/s/912842151751/scratchpad'; W=S+'/wt_research'; ME=S+'/research/C7'
sys.path[:0]=[W+'/tools/decomp_pipeline',W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',W+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator']
import naming_status as NS, census_pairs as CP, claims_of as CL
def tsv(p): return list(csv.DictReader(open(p,encoding='utf-8',errors='replace'),delimiter='\t',quoting=3))
def cached(n,f):
    p=ME+'/data/'+n+'.pkl'
    if os.path.exists(p): return pickle.load(open(p,'rb'))
    v=f(); pickle.dump(v,open(p,'wb')); return v
IN=tsv(ME+'/data/in.tsv')
ent=cached('ent',lambda: CP.catalog(W))
sets=cached('sets',NS.pdb_sets)
def pdb(s): return ''.join(sorted({'egor':'R','fablewin':'W','egod':'D'}[x] for x in sets.get(NS.norm(s),frozenset())|sets.get(s,frozenset())))
new=CL.newest([W+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'])
def claim(a):
    q=new.get(a); return q[1] if q and q[4].strip()=='claimed' else ''
bind=collections.defaultdict(dict)       # symbol -> {target: witness}
atgt=collections.defaultdict(dict)
for r in tsv(W+'/rebuild/oracles/reloc_bindings.tsv'): bind[r['symbol']][r['target']]=r['address']; atgt[r['target']][r['symbol']]=r['address']
selfs={r['address']:r for r in tsv(W+'/rebuild/oracles/self_symbols.tsv')}
sself=collections.defaultdict(set)
for a,r in selfs.items():
    if r['symbol']: sself[r['symbol']].add(a)
desc={r['address']:r for r in tsv(W+'/rebuild/oracles/descriptive_names.tsv')}
def owner(a): return NS.owner_source(ent[a]['Source']) if a in ent else ''
def path(src): return W+'/rebuild/src/compiled/'+src
def text(a):
    o=owner(a)
    return open(path(o),encoding='utf-8',errors='replace',newline='').read() if o else ''
def dem(L):
    L=list(L); o=subprocess.run(['llvm-undname'],input='\n'.join(L)+'\n',capture_output=True,text=True).stdout.split('\n\n')
    d={}
    for b in o:
        q=b.strip('\n').split('\n')
        if len(q)>=2: d[q[0]]=q[1]
    return d
