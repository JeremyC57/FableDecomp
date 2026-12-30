"""nm.py [files]: for each source: Leaf, in which PDB the exact name stands"""
import sys,re
P={p:set(open('SCRATCH/lanes/CB3/nx1/pdbsyms_%s.txt'%p,encoding='latin1').read().split('\n')) for p in('Ego_r','FableWin','Ego_d')}
for f in sys.argv[1:]:
    n=re.findall(r'^// Leaf: *(\S+)',open(f,encoding='latin1').read(),re.M)
    for x in n: print(f.split('/')[-1][:8],' '.join(p for p in P if x in P[p]) or 'NONE',x[:140],sep='\t')
