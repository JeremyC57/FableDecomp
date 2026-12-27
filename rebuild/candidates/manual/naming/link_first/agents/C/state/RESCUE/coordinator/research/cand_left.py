import sys,os; sys.argv=['x']+sys.argv[1:]; f=sys.argv[1]; sys.path.insert(0,os.environ['S']+'/research')
from _fo import *
import re
OPC=r'(?:__[A-Z]|_R[234]|_[0-9A-Z]|[0-9A-Z])'
def tokens(sym):
    if sym.startswith(('??_C@','??_R1')): return []
    m=re.match(r'\?\?'+OPC+r'(\w+(?:@\w+)*)@@',sym) or re.match(r'\?(\w+(?:@\w+)+)@@',sym)
    if m and '?$' not in m.group(1): return [c for c in m.group(1).split('@') if c and not c.isdigit()]
    m=re.match(r'\?\?'+OPC+r'(?:\?\$)?(\w+)@',sym)
    if m: return [m.group(1)]
    m=re.match(r'\?(\w+)@(?:\?\$)?(\w+)@',sym)
    if m: return [m.group(1),m.group(2)]
    m=re.match(r'\?(\w+)@@',sym) or re.match(r'\?\?\$(\w+)@',sym)
    return [m.group(1)] if m else []
bysrc={}
for x,kv in ent.items(): bysrc.setdefault('rebuild/src/compiled/'+kv.get('Source','-'),set()).add(x)
nm=NM.Namers(bysrc); have={x[:8] for x in os.listdir(CACHE)}; tot=set(); per=[]
for l in open(f):
    s=l.split('\t')[0].strip()
    if not s: continue
    t=tokens(s); c=set.intersection(*[nm(x) for x in t]) if t else set(); per.append((len(c),s[:90])); tot|=c
print(len(per),'symbols;',len(tot),'candidates;',len(tot-have),'without entry'); cp=nm('CCountedPointer'); print('of those named CCountedPointer (filler does them):',len((tot-have)&cp)); print(*sorted(per,reverse=True)[:8],sep='\n')

open(os.environ['S']+'/research/left.txt','w').write('\n'.join(sorted(tot-have)))
