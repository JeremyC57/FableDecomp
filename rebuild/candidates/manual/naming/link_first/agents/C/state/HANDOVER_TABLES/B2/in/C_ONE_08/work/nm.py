"""nm.py REGEX.. : addresses whose own name / bound name / wanted name matches; PDB name sets that match (first 6)"""
import sys,re
from rel import *
W0=os.environ['W'].rstrip('/')+'/'
A=[l.rstrip('\n').split('\t') for l in open('ADDR.tsv')]
for r in sys.argv[1:]:
    rx=re.compile(r); print('=====',r); own={}; bind=collections.defaultdict(set)
    for k,v in P.items():
        if k.endswith('#self'):
            if rx.search(v): print('  own',k[:8],v[:260])
        else:
            for s,t in v:
                if rx.search(s): bind[t,s].add(k)
    for (t,s),q in sorted(bind.items())[:14]: print('  bind',t,s[:260],len(q),sorted(q)[:3])
    for q in A:
        if len(q)>9 and rx.search(q[2]): print('  want',q[0],q[2][:260],q[9])
    for f in('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_pdb_names.tsv','egod_carved_names.tsv'):
        n=0
        for l in open(W0+'ghidra_out/'+f,encoding='latin1'):
            if rx.search(l):
                n+=1
                if n<=4: print('  pdb',f[:9],l.rstrip()[:300])
