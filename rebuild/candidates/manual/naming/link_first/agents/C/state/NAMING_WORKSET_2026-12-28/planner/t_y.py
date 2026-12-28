from engine import *
n=collections.Counter()
for f in how_ if 'how_' in globals() else SXF.values():
    x=Q.rd(Q.ORD+'ready/'+f) if os.path.exists(Q.ORD+'ready/'+f) else None
    if x:
        for h in lack(x):n[h]+=1
print(sum(n.values()),n.most_common(25))
C=pickle.load(open(BD+'cand1.pkl','rb'));m=collections.Counter()
for f,v in C.items():
    for o,x,*_ in v:
        for h in lack(x):m[h]+=1
print(sum(m.values()),m.most_common(12))
