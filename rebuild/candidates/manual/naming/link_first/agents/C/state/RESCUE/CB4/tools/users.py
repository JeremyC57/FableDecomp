"""users.py ADDR...: self at HEAD and every (name: rows) that landed rows use for ADDR (census pairs of the newest pkl)"""
import sys,os,pickle,glob,collections
P=pickle.load(open(sorted(glob.glob(os.environ.get('L','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4')+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
A=[a.lower().zfill(8) for a in sys.argv[1:]]; U={a:collections.defaultdict(set) for a in A}
for k,v in P.items():
    if k.endswith('#self'): continue
    for q in v:
        if q[1] in U: U[q[1]][q[0]].add(k)
for a in A:
    print(a,'SELF',(P.get(a+'#self') or '-')[:300])
    for n,r in U[a].items(): print('   ',n[:300],len(r),*sorted(r)[:10])
