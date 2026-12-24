import os,sys
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
import cmpx
G='??_GCFrontEndButton@NUISystem@@UAEPAXI@Z'; X='??1CFrontEndButton@NUISystem@@UAE@XZ'
for k,a,s in (('h1','0054ded0',X),('h5','0053e4e0','??1CMenuEntry@NUISystem@@UAE@XZ'),('h2','0054e1c0',G),('h2','0054ded0',X),('h2g','0054e1c0',G),('h2g','0054ded0',X),('h3','0054ded0',X),('h3g','0054ded0',X),('h4','0054ded0',X)): print(k,a,cmpx.cmpr(a,os.path.dirname(sys.argv[0])+'/%s.obj'%k,s))
