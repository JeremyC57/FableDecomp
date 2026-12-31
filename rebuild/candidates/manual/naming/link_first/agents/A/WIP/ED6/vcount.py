"""vcount.py PART VFILE : variants whose old text does not occur exactly once"""
import sys,os; sys.path.insert(0,'.'); part,f=sys.argv[1:3]; sys.argv=['x']
from base import *
ns={}; exec(open(f).read(),ns)
for v in ns['V']:
    p='w/%s/rebuild/'%part+('include/'+v[4] if len(v)==5 else 'src/compiled/'+ent[v[0]]['Source']); p=p if os.path.exists(p) else W+p[len('w/%s/'%part):]
    n=open(p,encoding='latin1').read().count(v[2]); 
    if n!=1: print(v[0],v[1],n)
print(len(ns['V']),'variants')
