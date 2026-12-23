"""base.py: the clang tables of every emitting row before any edit, against the VC7.1 objects: how far clang can be trusted."""
import pickle,os,collections,ct
S=os.environ['S']; R=S+'/research/RS2/work/'
d=pickle.load(open(R+'db.pkl','rb')); by=collections.defaultdict(dict)
for t,x in d['tables'].items():
    for o,s in x['emit'].items(): by[o][t]=s
from concurrent.futures import ThreadPoolExecutor
out={}
with ThreadPoolExecutor(1) as ex:
    for o,r in zip(sorted(by),ex.map(ct.row,sorted(by))): out[o]=r
pickle.dump(out,open(R+'base.pkl','wb'))
c=collections.Counter(); ex=collections.defaultdict(list)
for o,ts in by.items():
    e,tb,fn=out[o]
    for t,s in ts.items():
        k='row does not compile' if e else 'table not emitted' if t not in tb else 'equal' if tb[t]==s else 'equal but the destructor letter' if [x and x.replace('??_E','??_G') for x in tb[t]]==[x and x.replace('??_E','??_G') for x in s] else 'length' if len(tb[t])!=len(s) else 'differs'
        c[k]+=1; ex[k].append((o,t))
print(c)
for k in ex: print(k,ex[k][:6])
