"""pdbn.py: which PDB name sets hold a mangled name"""
import sys; from base import *
SETS={}
for k,f in (('Ego_r','egor_pdb_names'),('FableWin','fablewin_pdb_names'),('Ego_d','egod_carved_names')):
    p=f'{W}/ghidra_out/{f}.tsv'
    st=set()
    for l in open(p,encoding='utf-8',errors='replace'):
        if k=='Ego_d' and (l[:1]=='#' or l.rstrip('\n').split('\t')[-1]!='1' or '@std@@' in l): continue
        for q in l.rstrip('\n').split('\t'):
            if q[:1]=='?': st.add(q)
    SETS[k]=st
def sets(n): return [k for k in SETS if n in SETS[k]]
