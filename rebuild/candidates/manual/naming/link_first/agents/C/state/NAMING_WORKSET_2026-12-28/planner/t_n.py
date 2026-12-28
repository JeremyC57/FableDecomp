from pick import *
L=pickle.load(open(BD+'log8.pkl','rb'));N={}
for d in L.values():
    for f,v in d.items():
        if any(s>-1 for _,s,_ in v):continue
        if 'NONE' in v[0][2]:N[f]=v
n=collections.Counter()
P=[]
for f,v in sorted(N.items()):
    x=v[-1];k='only names' if 'types' not in x[0] else re.sub(r"'[^']*'|\d+|[0-9a-f]{8}",'#',x[2])[:80];n[k]+=1;P.append((k,Q.fa(f),x[0][-60:],x[2][:200],DEC.get(Q.fa(f))))
print(n.most_common(20))
import random;random.seed(5)
for p in random.sample([p for p in P if p[0]!='only names'],14):print(p)
print()
for p in random.sample([p for p in P if p[0]=='only names'],25):print(p[1],p[4])
