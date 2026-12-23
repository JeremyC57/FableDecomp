"""lists.py <lo> <hi> <out.tsv>: the list for batch.py for any address range (rows from lo to hi, 8 hex digits): auto_home for landed rows that are strong while other objects
carry a weak copy (equal or not), auto_nodtor, define:<macro>, auto_declare for the copies. Then: python3 tools/batch.py <out.tsv> <proven.tsv>. Uses work/final.pkl + work/copy.pkl."""
import sys,pickle,collections as C,os
H=os.environ['S']+'/research/RS4/'; lo,hi,out=sys.argv[1:4]; L=pickle.load(open(H+'work/final.pkl','rb')); R,fl=pickle.load(open(H+'work/copy.pkl','rb')); sys.path.insert(0,H+'tools')
import report as Q
X={('auto_home',r[1],r[0]) for r in R if r[7]==1 and r[6]==2 and lo<=r[1]<=hi}; n=len(X)
for d in L:
    if not lo<=d['ob']<=hi or d['n']==Q.SPAWN: continue
    clash=1 in(d['sel'],d['hsel'])
    if Q.nodtor(d): X.add(('auto_nodtor',d['ob'],d['n']))
    elif d['mac'] and 'TEST' not in d['mac'][0]: X.add(('define:'+d['mac'][0],d['ob'],d['n']))
    elif (d['beh']!='same' or d['sel']==1) and any(x[0].startswith('src/') for x in Q.SD.get((d['n'],d['ob']),{}).get('func',())): X.add(('auto_declare',d['ob'],d['n']))
open(out,'w').writelines('\t'.join(x)+'\n' for x in sorted(X,key=lambda t:t[1:])); print(C.Counter(x[0] for x in X))
