# unitopt.py ADDR [DEFINE,DEFINE | -] ... : compile the unit with extra defines in front; own function v HEAD's object, NEQ copies
from lib import *
import hashlib
a=sys.argv[1]; D=L+'/v10/uo'; os.makedirs(D,exist_ok=True); t=open(W+'/'+src(a)).read(); lf=re.search(r'^// Leaf: *(\S+)',t,re.M)[1]; pk=LT+'/pk_all/pk_all.py'
def run(ds,n):
    p=D+'/%s_%s.cpp'%(a,n); o=p[:-3]+'obj'; x=t
    for d in ds: x='#define %s\n'%d+x
    open(p,'w').write(x); 
    if os.path.exists(o): os.unlink(o)
    r=cc(os.path.relpath(p,W),o,flags(a))
    if not os.path.exists(o): return None,'CC '+str(r)[-300:]
    v=subprocess.run(['python3','-I','-B',pk,o,a,'--leaf='+lf,'--tsv'],capture_output=True,text=True).stdout.split('\n')
    return o,v
for i,q in enumerate(sys.argv[2:]):
    o,v=run([] if q=='-' else q.split(','),i)
    if not o: print(q,v); continue
    print('##',q,'|',v[0][-60:].strip(),'| EQ',sum(l.startswith('EQ') for l in v),'NEQ',[(l.split('\t')[2],l.split('\t')[5],l.split('\t')[6]) for l in v if l.startswith('NEQ')])
