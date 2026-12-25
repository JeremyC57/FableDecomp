"""unflat.py: a flattened model (void* __vftable) inside an overlay header gets its original body back"""
import os,re,edit,clp
D=clp.R+'ov/engine/'; I=clp.W+'rebuild/include/engine/'
rd=lambda p:open(p,encoding='utf-8',errors='surrogateescape').read().replace('\r\n','\n')
for h in sorted(os.listdir(D)):
    t=rd(D+h); n=0
    if not os.path.exists(I+h): continue
    o=rd(I+h)
    for c in set(re.findall(r'^\s*(?:class|struct)\s+(\w+)',t,re.M)):
        F=[f for f in edit.finds(t,c) if '__vftable' in t[f[1]:f[2]] and ('Virtual functions as retail' in t[f[1]:f[2]] or 'Functions the rows call' in t[f[1]:f[2]])]
        G=[f for f in edit.finds(o,c) if '__vftable' in o[f[1]:f[2]]]
        if not F: continue
        if len(F)!=len(G): print('??',h,c,len(F),len(G)); continue
        for f,g in reversed(list(zip(F,G))): t=t[:f[1]]+o[g[1]:g[2]]+t[f[2]:]; n+=1
    if n: print(h,n); open(D+h,'w',encoding='utf-8',errors='surrogateescape').write(t)
