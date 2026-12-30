import sys,struct,re
S='SCRATCH'; L=S+'/lanes/CB3/'; V=L+'nv/vtp/C_NENGINE_1/'; I=L+'in/C_NENGINE_1/'; sys.path.insert(0,L+'in/C_NEWROWS_1/control'); import fill_bytes as F
def sel(p,name):
    d,sec,sy=F.read(p); ps,ns=struct.unpack_from('<II',d,8); i=0; cs={}
    while i<ns:
        o=ps+18*i; na=d[o+17]; s=struct.unpack_from('<h',d,o+12)[0]
        if d[o+16]==3 and na and s>0 and struct.unpack_from('<I',d,o+8)[0]==0: cs[s]=d[o+18+14]
        i+=1+na
    for i,x in sy.items():
        if x[0]==name and x[2]>0: return cs.get(x[2],'none')
    return None
old={}
for l in open(I+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[0]==q[3]: old[q[0]]=q[1]
c={}
for r in open(I+'rows.txt').read().split():
    lf=re.search(r'^// Leaf: *(\S+)',open(I+'src/%s.cpp'%r).read(),re.M)[1]; a=sel(V+'h/%s.obj'%r,old.get(r,lf)); b=sel(V+'n/%s.obj'%r,lf); c.setdefault((a,b),[]).append(r)
    if a!=b and not(lf.startswith(('??$','??_G')) or '?$' in lf.split('@@')[0]): print('ORDINARY',r,a,b,lf)
for k,v in c.items(): print(k,len(v),' '.join(v) if k[0]!=k[1] else '')
