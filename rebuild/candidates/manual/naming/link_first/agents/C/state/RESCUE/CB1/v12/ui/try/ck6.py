import os,sys
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
import cmpx
for k in sys.argv[1:]:
    n,a,c,h=k.split(':'); o=os.path.dirname(os.path.abspath(sys.argv[0]))+'/%s_%s.obj'%(n,a)
    if not os.path.exists(o): print(k,'NO OBJ'); continue
    print(n,c,'ctor',cmpx.cmpr(a,o,'??0%s@NUISystem@@QAE@J@Z'%c),'dtor',cmpx.cmpr(h,o,'??1%s@NUISystem@@UAE@XZ'%c))
