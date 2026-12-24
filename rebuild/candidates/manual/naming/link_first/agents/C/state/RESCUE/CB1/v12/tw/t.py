import sys,re; sys.path.insert(0,__import__('os').environ['L']+'/t')
from lib import *
import cmpx
def strip(t,name):
    m=re.search(r'^(inline )?void \w+::%s\([^;{]*\)\s*\n\{'%name,t,re.M); i=m.end(); d=1
    while d: d+={'{':1,'}':-1}.get(t[i],0); i+=1
    return t[:m.start()]+t[i:]
for a,n in (('005a4cdd','InitialiseBuyableItems'),('005aceda','InitialiseBuyableItems'),('005a94bd','InitialiseBuyableItems'),('005ac10e','InitialiseBuyableItems'),('00590f0b','ConstructItemCategoryListPC')):
    p=src(a); t=open(p,encoding='latin1',newline='').read().replace('\r\n','\n'); leaf=re.search(r'^// Leaf: (\S+)',t,re.M)[1]
    for tag,x in (('asis',t),('nobody',strip(t,n))):
        q=os.path.dirname(p)+'/zz_%s_%s.cpp'%(tag,a); open(q,'w',encoding='latin1').write(x); o=L+'/v12/tw/%s_%s.obj'%(tag,a); r=cc(q,o,flags(a)); os.remove(q)
        if r[0]: print(a,tag,'COMPILE',r[1][-300:]); continue
        from neqx import read
        S,Y=read(o); c=[y[0] for y in Y if y[2]>0 and (y[0]==leaf or y[0].startswith(leaf+'@') or ('?'+leaf.split('::')[-1]+'@' in y[0]))]
        print(a,tag,leaf[:60],[ (z[:50],cmpx.cmpr(a,o,z)) for z in c[:2]],flush=True)
