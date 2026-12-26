"""inpdb.py FOLDER : per new name of HAND.tsv whether the exact spelling is in Ego_r / FableWin / Ego_d (E F D), else -"""
import os,sys,glob
W=os.environ.get('W','.'); H=[l.split('\t') for l in open(os.environ['KEEP']+'/'+sys.argv[1]+'/HAND.tsv').read().splitlines()[1:]]
N={h[2]:h[3] for h in H}; F={n:'' for n in N}
for t,p in(('E','ghidra_out/egor_obj_functions.tsv'),('F','ghidra_out/fablewin_obj_functions.tsv'),('D','ghidra_out/egod_carved_names.tsv')):
    c=glob.glob(p) or glob.glob('**/'+os.path.basename(p),recursive=True)
    if not c: print('no',p); continue
    for l in open(c[0],errors='replace'):
        for q in l.rstrip('\n').split('\t'):
            q=q.replace('_W','G') if '_W' in q and q not in F else q
            if q in F and t not in F[q]: F[q]+=t
for n,a in sorted(N.items(),key=lambda x:x[1]):
    if len(F[n])<2: print(a,F[n] or '-',n[:200],' '.join(h[0] for h in H if h[2]==n)[:60])
