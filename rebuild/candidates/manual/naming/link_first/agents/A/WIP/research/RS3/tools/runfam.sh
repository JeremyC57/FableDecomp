cd $(dirname $0)/..
python3 - <<'P'
import sys,pickle;sys.path.insert(0,'tools')
from tu import *
fam=pickle.load(open(ME+'fam.pkl','rb'))
allc={c for c in set().union(*fam.values()) if not any('<' in x or '`' in x or 'unnamed' in x for x in chain_of(c))}
big=[k for k in fam if len(fam[k])>40]; G=[sorted(allc-set().union(*[fam[k] for k in big]))]+[sorted(fam[k]&allc) for k in big]
print('left out (template or unnamed in the chain):',sorted(set().union(*fam.values())-allc))
for i,g in enumerate(G):
    t,sl,prob=tu(g); open(ME+'work/f%d.cpp'%i,'w').write(t); pickle.dump({c:[x['name'] for x in s] for c,s in sl.items()},open(ME+'work/f%d.exp'%i,'wb')); print(i,len(g),len(sl),'problems',len(prob),prob[:6])
P
