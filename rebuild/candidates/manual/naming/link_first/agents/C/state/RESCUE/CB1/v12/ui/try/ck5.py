import os,sys
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
import cmpx
for k in sys.argv[1:]:
  for a,s in (('005415f0','??0CDynamicList@NUISystem@@QAE@J@Z'),('00541870','??_GCDynamicList@NUISystem@@UAEPAXI@Z')): print(k,a,cmpx.cmpr(a,os.path.dirname(sys.argv[0])+'/%s.obj'%k,s))
