import sys; sys.path.insert(0,'tools')
from owners import *
OW=pickle.load(open('work/owners.pkl','rb')); L_=[(a,w) for a,w in sorted(OW.items()) if w and w[1]=='landed' and a in N]; k=C.Counter(); bad=[]
for i,(a,w) in enumerate(L_):
    p=LP+'obj/'+w[0]+'.obj'; p=p if os.path.exists(p) else next((LP+'obj/'+f for f in os.listdir(LP+'obj/') if f.startswith(w[0])),None)
    k['right address: '+str(check(a,N[a],p)=='equal')]+=1
    b=L_[(i+7)%len(L_)][0]; r=check(b,N[a],p); k['wrong address accepted: '+str(r=='equal')]+=1
    if r=='equal': bad.append((a,b,N[a],N[b]))
print(k); print(bad[:8])
# is an accepted wrong address a twin in retail (same bytes, same absolute call targets)?
def ab(a,n):
    F=funcs(P_[a]); d,rel=F[L.blank(N[a])]; return d,rel
tw=C.Counter(); no=[]
for i,(a,w) in enumerate(L_):
    b=L_[(i+7)%len(L_)][0]; p=LP+'obj/'+w[0]+'.obj'
    if check(b,N[a],p)!='equal': continue
    d,rel=funcs(p)[L.blank(N[a])]; x,y=pe.read(int(a,16),len(d)),pe.read(int(b,16),len(d)); A=[];B=[]
    for q,t,_ in rel:
        u,v=(int.from_bytes(z[q:q+4],'little') for z in(x,y)); A.append((u+int(a,16)+q+4)&0xffffffff if t==20 else u); B.append((v+int(b,16)+q+4)&0xffffffff if t==20 else v)
    s=A==B and mask(x,rel)==mask(y,rel); tw['twin in retail: '+str(s)]+=1
    if not s: no.append((a,b,N[a],[(hex(m),hex(n),r[2]) for m,n,r in zip(A,B,rel) if m!=n]))
print(tw); [print(z) for z in no[:6]]
