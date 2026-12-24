import os,sys
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
import cmpx
for k,a,s in (('k1','0054ded0','??1CFrontEndButton@NUISystem@@UAE@XZ'),('k2','0053e4e0','??1CMenuEntry@NUISystem@@UAE@XZ'),('k3','0054e1c0','??_GCFrontEndButton@NUISystem@@UAEPAXI@Z')): print(k,a,cmpx.cmpr(a,os.path.dirname(sys.argv[0])+'/%s.obj'%k,s))
