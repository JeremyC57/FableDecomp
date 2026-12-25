# pdbn.py KIT...: every new name of a kit against the PDB name sets
from lib import *
for k in sys.argv[1:]:
    q=[l.split('\t') for l in open(L+'/k/'+k+'/HAND.tsv').read().split('\n')[1:] if l]
    seen={}
    for x in q: seen.setdefault((x[2],x[3]),set()).add(x[0])
    for (n,t),rs in sorted(seen.items(),key=lambda z:z[0][1]):
        p=pdb(n); print(k,t,'SELF' if t in rs else 'callee',len(rs),p if p else 'NONE',n[:110] if not p else '')
