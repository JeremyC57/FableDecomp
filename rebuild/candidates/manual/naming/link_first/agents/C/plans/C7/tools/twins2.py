"""twins2.py: every home of my list (any name) with a byte twin (same instructions, same callees) within 0x4000"""
import sys; sys.path[:0]=['.','pylib']
from twins import *
for a,r in sorted(D.items()):
    L,tw=scan(a,0x4000)
    if L==0: print(a,'length not found',r['P'][:60]); continue
    if tw and L>=12: print(a,L,r['side'],r['P'][:140],'| used:',' ; '.join(x[:110] for x in sorted(used[a]))); [print('      twin %08x %+x %s'%(t,t-int(a,16),(D.get('%08x'%t,{}).get('P') or selfs.get('%08x'%t,{}).get('symbol','') or (ent.get('%08x'%t) or {}).get('Module','-'))[:150])) for t in tw[:3]]
