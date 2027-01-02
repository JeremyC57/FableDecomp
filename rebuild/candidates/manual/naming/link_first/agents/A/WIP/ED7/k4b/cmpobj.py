"""cmpobj.py : the kit's four objects compiled at the head of the build (o_old) and at the later head (o): every function, bytes and relocations. Private names with a hash of the path are left out of the name"""
import os,sys,re; K=os.path.dirname(os.path.abspath(__file__))+'/'; os.environ['K']=K; sys.argv=['x']*3; sys.path[:0]=[os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
from lib7 import funcs
n=lambda s: re.sub(r'\?A0x[0-9a-f]+','?A',s)
for a in '0041c090 009ff8d0 00b2d330 00b2efb0'.split():
    x,y=({n(k):(v[0],bytes(v[1]),[(r[0],r[1],n(r[2])) for r in v[2]]) for k,v in funcs(K+d+a+'.obj').items()} for d in ('o_old/','o/')); print(a,len(x),'functions,',sum(x.get(k)!=y.get(k) for k in set(x)|set(y)),'differ')
