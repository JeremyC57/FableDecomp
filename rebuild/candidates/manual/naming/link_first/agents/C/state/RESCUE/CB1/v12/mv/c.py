"""c.py FILE FLAGS.. [-v]: file with a Leaf line, name begins with the row's address"""
import sys,os; sys.path.insert(0,os.environ['L']+'/v12/mv'); from d import *
p=os.path.abspath(sys.argv[1]) if sys.argv[1][0]=='/' else V12+sys.argv[1]; a=os.path.basename(p)[:8]; fl=[x for x in sys.argv[2:] if x!='-v']; t=open(p,encoding='latin-1').read(); w='w/'+os.path.basename(p)[:-4]
n,r=allrun([(w,t,fl,[V12+'inc'])],1)[0]
if isinstance(r,str): print(r); sys.exit()
print(a,cmp(a,V12+'o/%s/x.obj'%w,leafof(t),1,'-v' in sys.argv)); print({k[:60]:z for k,z in r.items()})
