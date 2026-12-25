"""sigall.py KIT...: every own name (kept or new) and every callee name of a kit's rows against the three PDB name sets. A name in no set, whose function and class part
(up to the access letter) stands in a set with another signature, is printed with the PDB spellings. Own names: Leaf line of the kit source, else HEAD's name."""
import sys,re,glob,os,pickle
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; G='/home/user/FableDecomp/ghidra_out/'
N=lambda s:re.sub(r'\?A0x[0-9a-f]{0,8}@','?A0x@',s)
P=pickle.load(open(sorted(glob.glob(L+'r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
SS=dict(l.split('\t')[:2] for l in open('/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/rebuild/oracles/self_symbols.tsv') if '\t' in l)
A={}; S=set()
def pre(n): 
    m=re.match(r'(.*?@@)[A-Z]',n) if not n.startswith('??$') and '?$' not in n else None
    return m[1] if m else None
for f in('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'):
    for l in open(G+f,errors='replace'):
        for x in l.rstrip('\n').split('\t'):
            if x.startswith('?'): x=N(x); S.add(x); k=pre(x); k and A.setdefault(k,set()).add(x)
def chk(n):
    n=N(n)
    if n in S: return None
    k=pre(n); return A.get(k) if k else None
for K in sys.argv[1:]:
    new=dict(l.split('=',1) for l in open(L+f'in/{K}/names.txt').read().split('\n') if '=' in l); rows=open(L+f'in/{K}/rows.txt').read().split(); c=0; seen=set()
    for r in rows:
        n=new.get(r) or SS.get(r,'').strip(); q=chk(n) if n else None; c+=1
        if q: print(K,'OWN',r,n,'| PDB:',' '.join(sorted(q))[:400])
        for x,t in P.get(r,()):
            y=new.get(t) or x; q=chk(y)
            if q and (y,t) not in seen: seen.add((y,t)); print(K,'CALLEE',r,'->',t,y,'| PDB:',' '.join(sorted(q))[:300])
    print(K,'own names checked',c)
