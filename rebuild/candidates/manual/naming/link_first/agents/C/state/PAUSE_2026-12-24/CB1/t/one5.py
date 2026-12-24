import sys,os; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
a='00af86c0'; O=os.environ['L']+'/obj'; h=O+'/z_head.obj'; t=os.path.dirname(src(a))+'/_h_%s.cpp'%a; open(W+'/'+t,'w').write(head(src(a)))
try: print(cc(t,h,flags(a)))
finally: os.unlink(W+'/'+t)
r=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',h,a,'--leaf=x','--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,cwd=W); print(r.stdout[:1500],r.stderr[-600:])
