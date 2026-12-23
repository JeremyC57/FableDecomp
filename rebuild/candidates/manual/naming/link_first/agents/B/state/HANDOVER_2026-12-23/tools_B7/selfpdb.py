# selfpdb.py KDIR : each new self of HAND.tsv: which PDB name sets hold it; prints row old -> new, module::name at HEAD
import sys,re
K='LANEROOT/p9_b7/'+sys.argv[1]+'/'; G='REPO/ghidra_out/'
H=[l.split('\t') for l in open(K+'HAND.tsv').read().split('\n')[1:] if l]; N={h[0]:h[2] for h in H if h[0]==h[3] and h[1]!=h[2]}; W={}
for f in ('egor_pdb_names','fablewin_pdb_names','egod_carved_names'):
    v=set(N.values())
    for l in open(G+f+'.tsv',encoding='utf-8',errors='replace'):
        for q in l.rstrip('\n').split('\t'):
            if q in v: W.setdefault(q,set()).add(f[:7])
for a,n in N.items(): print(a,sorted(W.get(n,())),n[:170])
