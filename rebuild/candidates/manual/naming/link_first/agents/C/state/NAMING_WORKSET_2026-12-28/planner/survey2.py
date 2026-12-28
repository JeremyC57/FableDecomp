from cover import *
H=how();R=pickle.load(open(BD+'survey.pkl','rb')) if os.path.exists(BD+'survey.pkl') else {}
if not R:
    for (a,k),v in CA.items():R[a]=v
n=collections.Counter();why=collections.Counter();ex={};full=0;tot=0
for a,r in R.items():
    f=SXF[a];z=cover(f,r,H);tot+=1;full+=all(k for _,k,_ in z)
    for l,k,p in z:
        n[k]+=1;w=re.sub(r'\b[0-9a-f]{8}\b','#',p)[:34];why[k,w]+=1;ex.setdefault((k,w),[]).append((a,l[0],p[:230],l[2][:130]))
print(tot,'files, all lines fulfilled',full,n)
import random
for k,v in why.most_common(40):
    print(v,k)
    for e in random.sample(ex[k],min(2,len(ex[k]))):print('       ',e)
