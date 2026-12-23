from callcls import *
import proof,ccrow,copies
def tabsize(o):
    r={}
    for k in range(1,len(o.secs)+1):
        for s in o.syms.values():
            if s[1]==k and s[0].startswith('??_7'): r[s[0]]=(o.secs[k-1][3]-s[2], [x[1] for x in copies.relocs(o,s[0])])
    return r
c=collections.Counter(); bad=[]
for (g,r),v in proof.P.items():
    if g!='dtor' or v[1]!='yes': continue
    for part in v[3].split(' ; '): c[part.split('home: ')[-1].split('@')[0][:14]]+=1
    p=ME+'/work/cc/dtor/%s.obj'%r; o=L.Obj(open(p,'rb').read()); a,b=tabsize(copies.obj(r)),tabsize(o)
    if a!=b: bad.append((r,[(k,a.get(k),b.get(k)) for k in set(a)|set(b) if a.get(k)!=b.get(k)][:2]))
print(c); print(len(bad)); 
for x in bad[:12]: print(str(x)[:400])
for (g,r),v in proof.P.items():
    if g=='dtor' and v[1]=='yes' and 'home: equal' not in v[3]: print(r,v[3][:260])
# deliberate mistake: a wrong instruction in the source must be reported
r='004d63fb'; t=open(ME+'/work/cc/dtor/%s.cpp'%r).read(); print(re.findall(r'0x[0-9a-f]+|\b\d+\b',re.sub(r'//[^\n]*','',t))[:12])
