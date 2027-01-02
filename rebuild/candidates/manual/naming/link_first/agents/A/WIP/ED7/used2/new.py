"""new.py : the eight trial objects: names nobody has (tables, Leaf lines, landed objects of the symbol cache), and every copy that the landed object has not or has in another form, against the home's object"""
import os,sys,pickle,glob; sys.path.insert(0,os.environ['KEEP']+'/used2'); from trial import *
D,_,_=pickle.load(open(os.environ['L']+'/helpers/d.pkl','rb')); inv={}
for a,d in D.items():
    for n in d: inv.setdefault(H(n),[]).append(a)
for a in ('0066ccc0','00a148d0','00df5c90','00436fb0','007d2260','004f932c','0053cef6','00b67ec0'):
    p=Q+a+'.obj'; old,uo=syms(obj(a)); 
    print('==',a,'landed object: undefined names without an address:',[(u[:80],'defined in %d landed objects %s'%(len(inv.get(H(u),[])),inv.get(H(u),[])[:3])) for u in uo if not ADDR(u) and not u.startswith(('__','??_C'))])
    B,ub=syms(p); print('   trial: undefined without an address',[(u[:80],len(inv.get(H(u),[]))) for u in ub if not ADDR(u) and not u.startswith(('__','??_C'))])
    for z,v in sorted(B.items()):
        if old.get(z)==v: continue
        h=ADDR(z); 
        if h and h in CAT: G,_=syms(obj(h)); w='equal' if G.get(z)==v else 'not in home object' if z not in G else 'DIFFERS from home'
        else:
            o=[x for x in inv.get(z,[]) if x!=a][:400]; w='no address; in %d landed objects'%len(o)
        print('   copy',z[:100],h,w,len(v[0]))
