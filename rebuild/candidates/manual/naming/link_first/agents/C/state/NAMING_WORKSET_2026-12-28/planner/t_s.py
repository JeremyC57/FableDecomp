from pick import *
L=pickle.load(open(BD+os.environ['LOGF'],'rb'));H=how()
import random
n=collections.Counter();ex=collections.defaultdict(list)
for f,v in (L.items() if not isinstance(next(iter(L.values()),0),dict) else [(f,x) for d in L.values() for f,x in d.items()]):
    if any(s>-1 for _,s,_ in v):n['compiled']+=1;continue
    m=re.sub(r"'[^']*'|\d+",'#',v[0][2]);n[m[:90]]+=1;ex[m[:90]].append((Q.fa(f),v[0][0][:120],v[0][2][:260]))
for k,c in n.most_common(int(os.environ.get('N','14'))):
    print(c,k)
    for e in ex[k][:3]:print('     ',*e)
