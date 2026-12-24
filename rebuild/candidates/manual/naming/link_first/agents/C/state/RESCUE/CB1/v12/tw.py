from lib import *
import cmpx
for u,a in (('00590f0b','005907ab'),('005ac10e','005a30a1')):
    o=L+'/v12/cx/%s.obj'%u; r=cc(src(u),o,flags(u)); lf=re.search(r'^//\s*Leaf:\s*(\S+)',open(src(a),encoding='latin1').read(),re.M)[1]
    print(u,r[0],a,cmpx.cmpr(a,o,lf),'flags',flags(u),'|',flags(a))
