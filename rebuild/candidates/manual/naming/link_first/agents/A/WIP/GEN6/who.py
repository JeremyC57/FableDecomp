import sys
A=sys.argv[1:]; sys.argv=['x']
import os; sys.path.insert(0,os.environ['L'])
from tiers import *
O={l.split('\t')[0] for l in open(L+'/trk/OPEN.tsv')}
N={}
for l in open(L+'/trk/NAMES.tsv'):
    p=l.rstrip('\n').split('\t'); N.setdefault(p[0],p)
for a in A:
    abs_=[(fn(v) if nm=='.text' else '%s:%08x'%(nm,v)) for nm,v in absrefs(int(a,16))]
    print(a,'C' if a in claims else '-',(N.get(a) or ['']*4)[3],(SELF.get(a) or CAT.get(a,{}).get('Source','NOT LANDED'))[:110],'\n    callers',' '.join(x+k+('' if x in claims else '*') for x,k in callers(a)),'| abs',' '.join(abs_[:12]),'\n    bound',' ; '.join(s[:90]+'@'+w for s,w in BC.get(a,[]))[:700])
