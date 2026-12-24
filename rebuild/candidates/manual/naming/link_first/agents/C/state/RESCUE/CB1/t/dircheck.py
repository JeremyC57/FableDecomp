"""dircheck.py KIT...: direction check of every changed name of k/KIT/HAND.tsv (own names and callees) against the three PDB name sets"""
import sys,os
L=os.environ['L']; G='/home/user/FableDecomp/ghidra_out/'
PDB=[{t for l in open(G+f,errors='replace') if l[0]!='#' for t in l.rstrip('\n').split('\t') if t[:1] in '?_@'} for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv')]
st=lambda n:''.join('RWD'[i] if n in s else '-' for i,s in enumerate(PDB))
for k in sys.argv[1:]:
    c={}; bad=[]; seen=set()
    for l in open(L+'/k/%s/HAND.tsv'%k).read().splitlines()[1:]:
        q=l.split('\t')
        if len(q)<4 or q[1]==q[2]: continue
        o,n=st(q[1]),st(q[2]); key=('PDB' if o!='---' else 'none')+' -> '+('PDB' if n!='---' else 'none'); c[key]=c.get(key,0)+1
        if o!='---' and n=='---': bad.append((q[0],q[3],q[1],q[2],o))
    print(k,c)
    for b in bad: print('  WRONG WAY?','\t'.join(b)[:330])
