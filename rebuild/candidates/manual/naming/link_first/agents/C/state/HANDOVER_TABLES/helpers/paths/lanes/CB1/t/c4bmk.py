import sys,os,json
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
import c4b
sys.path.insert(0,LT+'/coordinator'); from objeq_rename import coff
from concurrent.futures import ThreadPoolExecutor
def one(a):
    o=L+'/obj/%s.new.obj'%a
    if os.path.exists(o): os.remove(o)
    k,m=cc(src(a),o,flags(a))
    if k: return a,None,m[-400:]
    s=[x['name'] for x in coff(o)[1].values() if x['sec']>0 and x['name'].startswith('??$_Construct@')]
    d=[x['name'] for x in coff(o)[1].values() if x['sec']>0 and x['cls'] in (2,3) and x['name'].startswith('?')]
    return a,s,d
lf={}
with ThreadPoolExecutor(3) as ex:
    for a,s,m in ex.map(one,sorted(c4b.T)):
        if s is None: print(a,'CC',m)
        else: print(a,s,[x for x in m if x not in s][:6]); lf[a]=s[0] if len(s)==1 else '?'
json.dump(lf,open(L+'/k/c4b_leaf.json','w'))
